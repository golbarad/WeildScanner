#include "framesynchronizer.h"
#include <array>

FrameSynchronizer::FrameSynchronizer(QObject *parent) : QObject(parent)
{
    qRegisterMetaType<DualFrame>("FrameSynchronizer::DualFrame");
    m_LeftCam = new CameraOpenCv(this);
    m_RightCam = new CameraOpenCv(this);

    // Подключаем обработчик захвата каждой камеры
    std::array cameras = {m_LeftCam, m_RightCam};
    for (int id = 0; id < 2; ++id) {
        connect(cameras[id], &ICamera::frameCaptured, this,
            [this, id](const cv::Mat &image, qint64 timestampNs) {
                acceptFrame(id, image, timestampNs / 1'000'000);
            }, Qt::DirectConnection);
    }
}

FrameSynchronizer::~FrameSynchronizer()
{
    stop();
    //delete  m_LeftCam;
    //delete  m_RightCam;
}

bool FrameSynchronizer::start(QSize size, int fps, int max_skew_ms)
{
    stop();
    if (size.isEmpty() || fps <= 0 || max_skew_ms < 0) return false;
    // Запуск захвата с камер
    std::array cameras = {m_LeftCam, m_RightCam};
    for (int id = 0; id < 2; id++) {
        auto camera = cameras[id];
        // Подключаем обраточик ошибки захвата
        connect(camera, &ICamera::captureError, this,
            [this, id, generation = m_generation](const QString &error) {
                if (generation != m_generation) return;
                stop();
                emit captureError(tr("Камера %1: %2").arg(id).arg(error));
            }, Qt::QueuedConnection);
        if (camera->start(ICamera::Device{id, fps, size}) != ICamera::OperationResult::Success) {
            stop();
            emit captureError(tr("Не удалось запустить /dev/video%1.").arg(id));
            return false;
        }
    }
    QMutexLocker lock(&m_mutex);
    m_maxSkewMs = max_skew_ms;
    m_running = true;
    return true;
}

void FrameSynchronizer::stop()
{
    ++m_generation;
    {
        QMutexLocker lock(&m_mutex);
        m_running = false;
        m_pending = {};
    }
    std::array cameras = {m_LeftCam, m_RightCam};
    for (auto camera : cameras) {
        disconnect(camera, &ICamera::captureError, this, nullptr);
        camera->stopCamera();
    }
}

void FrameSynchronizer::acceptFrame(int id, const cv::Mat &image, qint64 timestampMs)
{
    if (image.empty()) return;
    QMutexLocker lock(&m_mutex);
    if (!m_running) return;

    // Храним только последний непарный кадр каждой камеры.
    if (id == 0) {
        m_pending.left_frame = image;
        m_pending.leftTimestampMs = timestampMs;
    } else {
        m_pending.right_frame = image;
        m_pending.rightTimestampMs = timestampMs;
    }
    if (m_pending.left_frame.empty() || m_pending.right_frame.empty()) return;

    const auto deltaMs = m_pending.leftTimestampMs - m_pending.rightTimestampMs;
    if (deltaMs < -m_maxSkewMs) {
        m_pending.left_frame.release();
    } else if (deltaMs > m_maxSkewMs) {
        m_pending.right_frame.release();
    } else {
        const auto pair = m_pending;
        m_pending = {};
        lock.unlock();
        emit frameReady(pair);
    }
}
