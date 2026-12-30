#include "apcamera/easyimageview.h"
#include "weild_processor/weildprocessingpool.h"
#include "weild_processor/weildsynthetic.h"
#include <QSignalSpy>
#include <QTest>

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

    void staleErrorAfterRestart()
    {
        FrameSynchronizer sync;
        QSignalSpy errors(&sync, &FrameSynchronizer::captureError);
        QVERIFY(sync.start({100,100}));
        devices[1]->captureError("previous session");
        QVERIFY(sync.start({100,100}));
        QCoreApplication::sendPostedEvents(&sync, QEvent::MetaCall);
        QCOMPARE(errors.count(), 0);
        QVERIFY(devices[0] && devices[1]);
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
        devices[1]->frameCaptured(right, 42'000'000);
        devices[0]->frameCaptured(left, 43'000'000);
        QTRY_COMPARE(processed.count(), 1);
        const auto pair = processed.first().first().value<FrameSynchronizer::DualFrame>();
        QCOMPARE(pair.leftTimestampMs, qint64(43));
        QCOMPARE(pair.rightTimestampMs, qint64(42));
        QVERIFY(pair.left_frame.data == left.data);
        QVERIFY(pair.right_frame.data == right.data);
        const auto image = view.grab().toImage();
        QCOMPARE(qGray(image.pixel(50,55)), 30);
        QCOMPARE(qGray(image.pixel(154,55)), 220);
    }

    void detectorSharesUnmodifiedFrame()
    {
        const auto image=WeildSynthetic::frame(2.5);
        const auto original=image.clone();
        const WeildDetect detector({},WeildSynthetic::calibration());
        const auto result=detector.process(image,1,0);

        QVERIFY2(result.detected,qPrintable(result.diagnostic));
        QCOMPARE(result.landmarkPixels.size(),size_t(3));
        QVERIFY(result.overlay.left_frame.data==image.data);
        QVERIFY(result.overlay.right_frame.empty());
        QCOMPARE(cv::norm(image,original,cv::NORM_INF),0.0);
    }

    void poolPublishesAndClearsSingleFrame()
    {
        WeildProcessingPool pool;
        QVERIFY(pool.configure({},WeildSynthetic::calibration()));
        QSignalSpy frames(&pool,&WeildProcessingPool::imageProcessed);
        QSignalSpy measurements(&pool,&WeildProcessingPool::measurementReady);
        const auto image=WeildSynthetic::frame(2.5);
        pool.submitFrame(image,0);
        QTRY_COMPARE_WITH_TIMEOUT(measurements.size(),1,2000);
        QCOMPARE(frames.size(),1);

        const auto pair=qvariant_cast<FrameSynchronizer::DualFrame>(frames.first().first());
        const auto result=qvariant_cast<WeildDetect::Result>(measurements.first().first());
        QVERIFY(!pair.left_frame.empty());
        QVERIFY(pair.right_frame.empty());
        QVERIFY(pair.left_frame.data!=image.data); // The pool owns a snapshot of the input.
        QVERIFY(result.overlay.left_frame.data==pair.left_frame.data);
        QVERIFY(result.overlay.right_frame.data==pair.right_frame.data);

        pool.reset();
        const auto cleared=qvariant_cast<WeildDetect::Result>(measurements.last().first());
        QVERIFY(cleared.overlay.empty());
        QCOMPARE(frames.size(),1);
    }

    void viewRendersEachSide()
    {
        EasyImageView view;
        view.resize(244,120);
        const auto render=[&] {
            QImage canvas(view.size(),QImage::Format_RGB32);
            view.render(&canvas);
            return canvas;
        };
        const auto blank=render();

        WeildDetect::Result result;
        result.overlay.left_frame=cv::Mat(120,120,CV_8UC1,cv::Scalar(64));
        result.overlay.right_frame=cv::Mat(120,120,CV_8UC3,cv::Scalar(30,60,120));
        result.landmarkPixels={{60,60}};
        view.updateResult(result);
        const auto both=render();
        QCOMPARE(both.pixelColor(30,70),QColor(64,64,64));
        QCOMPARE(both.pixelColor(154,70),QColor(120,60,30));
        QVERIFY(both.pixelColor(65,60).red()>200);
        QCOMPARE(both.pixelColor(189,60),QColor(120,60,30));

        view.updateImage(result.overlay);
        QCOMPARE(render().pixelColor(65,60),QColor(64,64,64));

        result.overlay.left_frame.release();
        view.updateResult(result);
        QCOMPARE(render().pixelColor(122,70),QColor(120,60,30));

        view.updateResult({});
        QCOMPARE(render(),blank);
    }
};

QTEST_MAIN(DualFrameTests)
#include "dualframe_tests.moc"
