#include "frameweildprocessing.h"
#include <QThread>

void FrameWeildProcessing::processFrame(const FrameSynchronizer::DualFrame &frames, quint64 id, qint64 timestamp,
    quint64 generation, WeildDetect::Parameters parameters, WeildDetect::Calibration calibration)
{
    Q_ASSERT(QThread::currentThread() == thread());
    WeildDetect::Result result;
    result.frameId = id;
    try {
        QString error;
        if (m_detect.configure(parameters,calibration,&error))
            result=m_detect.process(frames.left_frame,id,timestamp);
        else result.diagnostic=error;
    }
    catch (const std::exception &e) {
        result.diagnostic=QString::fromUtf8(e.what());
    }
    // Координаты разметки относятся к левому кадру. Сохраняем оба для отображения.
    result.overlay=frames;
    result.generation=generation;
    emit processingFinished(result);
}
