#pragma once

#include "apcamera/cameraopencv.h"
#include <array>

// Формирует пары по времени получения кадров двух камер.
class FrameSynchronizer : public QObject
{
    Q_OBJECT
public:
    struct DualFrame {
        cv::Mat left_frame;
        cv::Mat right_frame;
        qint64 leftTimestampMs = 0;
        qint64 rightTimestampMs = 0;

        bool empty() const { return left_frame.empty() && right_frame.empty(); }
    };

    explicit FrameSynchronizer(QObject *parent = nullptr);
    ~FrameSynchronizer() override;
    // start/stop вызываются в потоке владельца, acceptFrame — в потоках камер.
    bool start(QSize size, int fps = 80, int max_skew_ms = 10);
    void stop();

signals:
    void frameReady(FrameSynchronizer::DualFrame frames);
    void captureError(QString message);

private:
    void acceptFrame(int id, const cv::Mat &image, qint64 timestampMs);

    QMutex m_mutex;
    // текущее изображение с двух камер
    DualFrame m_pending;
    int m_maxSkewMs = 0;
    bool m_running = false;
    int m_startedCameras = 0;
    quint64 m_generation = 0;
    std::array<CameraOpenCv, 2> m_cameras;
};

Q_DECLARE_METATYPE(FrameSynchronizer::DualFrame)
