#include <QtTest>
#include "apcamera/easyimageview.h"
#include "weild_processor/weildprocessingpool.h"

namespace {
CameraOpenCv *devices[2] = {};
int failedDevice = -1;
}

// В тестовой сборке подаём кадры с заданным временем через реальные сигналы ICamera.
CameraOpenCv::CameraOpenCv(QObject *parent) : ICamera(parent) {}
CameraOpenCv::~CameraOpenCv() = default;

ICamera::OperationResult CameraOpenCv::start(const Source &source)
{
    const auto *device = std::get_if<Device>(&source);
    if (!device || device->id < 0 || device->id > 1 || device->id == failedDevice)
        return OperationResult::Failed;
    devices[device->id] = this;
    return OperationResult::Success;
}

ICamera::OperationResult CameraOpenCv::stopCamera()
{
    for (auto &device : devices)
        if (device == this) device = nullptr;
    return OperationResult::Success;
}

class DualFrameTests : public QObject
{
    Q_OBJECT
    const cv::Mat left{cv::Size(100,100), CV_8UC1, cv::Scalar(30)};
    const cv::Mat right{cv::Size(100,100), CV_8UC1, cv::Scalar(220)};

private slots:
    void pairing()
    {
        FrameSynchronizer sync;
        QSignalSpy pairs(&sync, &FrameSynchronizer::frameReady);
        QVERIFY(sync.start({100,100}, 80, 10));
        QVERIFY(devices[0] && devices[1] && devices[0] != devices[1]);
        constexpr qint64 ms = 1'000'000;
        constexpr qint64 base = 10'000'000'000LL;
        devices[0]->frameCaptured(left, base + 11*ms - 1);
        devices[1]->frameCaptured(right, base + 21*ms);
        QCOMPARE(pairs.count(), 0);
        // После отсечения долей миллисекунды разница равна ровно 10 мс.
        devices[0]->frameCaptured(left, base + 31*ms + 500'000);
        QCOMPARE(pairs.count(), 1);
        auto pair = pairs.takeFirst().first().value<FrameSynchronizer::DualFrame>();
        QCOMPARE(pair.leftTimestampMs, base / ms + 31);
        QCOMPARE(pair.rightTimestampMs, base / ms + 21);

        devices[1]->frameCaptured(right, base + 32*ms);
        devices[0]->frameCaptured(left, base + 50*ms);
        devices[0]->frameCaptured(left, base + 51*ms);
        QCOMPARE(pairs.count(), 0);
        devices[1]->frameCaptured(right, base + 52*ms);
        QCOMPARE(pairs.count(), 1);
        pair = pairs.takeFirst().first().value<FrameSynchronizer::DualFrame>();
        QCOMPARE(pair.leftTimestampMs, base / ms + 51);
        QCOMPARE(pair.rightTimestampMs, base / ms + 52);

        devices[0]->frameCaptured(left, 60);
        sync.stop();
        QVERIFY(!devices[0] && !devices[1]);
        QVERIFY(sync.start({100,100}, 80, 10));
        devices[1]->frameCaptured(right, 61);
        QCOMPARE(pairs.count(), 0);
    }

    void cameraFailure()
    {
        FrameSynchronizer sync;
        QSignalSpy errors(&sync, &FrameSynchronizer::captureError);
        failedDevice = 1;
        const bool started = sync.start({100,100});
        failedDevice = -1;
        QVERIFY(!started);
        QVERIFY(!devices[0] && !devices[1]);
        QCOMPARE(errors.count(), 1);
        QVERIFY(sync.start({100,100}));
        devices[0]->captureError("read failed");
        QTRY_COMPARE(errors.count(), 2);
        QVERIFY(!devices[0] && !devices[1]);
    }

    void processingAndDisplay()
    {
        WeildProcessingPool pool;
        FrameSynchronizer sync;
        EasyImageView view;
        view.resize(204,100);
        connect(&sync, &FrameSynchronizer::frameReady, &pool, &WeildProcessingPool::submitPair,
                Qt::DirectConnection);
        connect(&pool, &WeildProcessingPool::measurementReady, &view, &EasyImageView::updateResult);
        QSignalSpy processed(&pool, &WeildProcessingPool::imageProcessed);
        QVERIFY(sync.start({100,100}));
        devices[1]->frameCaptured(right, 42);
        devices[0]->frameCaptured(left, 43);
        QTRY_COMPARE(processed.count(), 1);
        const auto image = view.grab().toImage();
        QCOMPARE(qGray(image.pixel(50,55)), 30);
        QCOMPARE(qGray(image.pixel(154,55)), 220);
    }
};

QTEST_MAIN(DualFrameTests)
#include "dualframe_tests.moc"
