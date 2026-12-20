#pragma once

#include "apcamera/cameraopencv.h"
#include <array>

/*
    Класс инкапсулирующий синхрзацию потоков двух камер
*/
class FrameSynchronizer : public QObject
{
    Q_OBJECT
public:
    struct DualFrame {
        cv::Mat left_frame;
        cv::Mat right_frame;
        qint64 leftTimestampNs = 0;
        qint64 rightTimestampNs = 0;

        bool empty() const { return left_frame.empty() && right_frame.empty(); }
    };

    explicit FrameSynchronizer(QObject *parent = nullptr);
    ~FrameSynchronizer() override;

    // потокобезопасный запуск синхрнизатора
    bool start(QSize size, int fps = 80, qint64 max_skew_ms = 10000000);
    void stop();

signals:
    void frameReady(FrameSynchronizer::DualFrame frames);
    void captureError(QString message);

private:
    void acceptFrame(int id, const cv::Mat &image, qint64 timestampNs);

    CameraOpenCv *m_LeftCam;
    CameraOpenCv *m_RightCam;

    //мюьтекс синхронизации
    QMutex m_mutex;
    // текущее изображение с двух камер
    DualFrame m_pending;
    // макисмаьная задержка
    qint64 m_max_skew_ms = 0;
    bool m_running = false;
    quint64 m_generation = 0;
};

Q_DECLARE_METATYPE(FrameSynchronizer::DualFrame)
