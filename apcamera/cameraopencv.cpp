#include "cameraopencv.h"
#include "queuedcall.h"
#include "weild_processor/weildsynthetic.h"
#include <QMetaMethod>
#include <QDebug>
#include <algorithm>
#include <cmath>
#include <chrono>
#include <exception>

CameraOpenCv::CameraOpenCv(QObject *parent) : ICamera(nullptr)
{
    Q_UNUSED(parent)
    m_timerCap=new QTimer(this);
    m_timerCap->setTimerType(Qt::PreciseTimer);
    connect(m_timerCap,&QTimer::timeout,this,&CameraOpenCv::captureCameraFrame);
    m_thread=new QThread;
    moveToThread(m_thread);
    m_thread->start();
}

CameraOpenCv::~CameraOpenCv()
{
    QThread *ownerThread=QThread::currentThread();
    if (ownerThread==m_thread)
        qFatal("CameraOpenCv must be destroyed outside its capture thread");

    const auto result=runInCameraThread(
        [this,ownerThread]{
            stopInThread(); moveToThread(ownerThread);
            return thread()==ownerThread;
        },QDeadlineTimer(QDeadlineTimer::Forever));
    if (result!=OperationResult::Success)
        qFatal("CameraOpenCv could not finish cleanup in its capture thread");
    m_thread->quit();
    m_thread->wait();
    delete m_thread;
}

//Управаление камерой в отдельном потоке
//с блокирующим ождианием заршения операции operation
CameraOpenCv::OperationResult CameraOpenCv::runInCameraThread(
    std::function<bool()> operation, QDeadlineTimer deadline)
{
    if (QThread::currentThread()==m_thread)
        return OperationResult::WrongThread;
    if (!m_thread->isRunning())
        return OperationResult::ThreadNotRunning;

    auto state=QSharedPointer<Completion>::create();
    QMutexLocker lock(&state->mutex);
    const bool queued=postToThread(this,[this,state,operation=std::move(operation)]{
        bool success=false;
        QString error;
        try {
            //выполняемая операция
            success=operation();
        } catch (const std::exception &e) {
            error=QString::fromUtf8(e.what());
        } catch (...) {
            error=QStringLiteral("Unknown camera operation error");
        }
        if (!error.isEmpty()) {
            qDebug() << "operation error";
            try {
                stopInThread();
            } catch (...) {}
        }
        {
            QMutexLocker lock(&state->mutex);
            state->success=success;
            state->done=true;
            state->condition.wakeAll();
        }
        if (!error.isEmpty()) emit captureError(error);
    });

    if (!queued) return OperationResult::Failed;
    while (!state->done) {
        const bool notified = deadline.isForever()
            ? state->condition.wait(&state->mutex)
            : state->condition.wait(&state->mutex, static_cast<unsigned long>(deadline.remainingTime()));
        if (!notified && !state->done) {
            lock.unlock();
            emit captureError(QStringLiteral("Camera command timed out; it may still complete"));
            return OperationResult::Timeout;
        }
    }
    return state->success ? OperationResult::Success : OperationResult::Failed;
}

ICamera::OperationResult CameraOpenCv::start(const Source &source)
{
    if (const auto *device=std::get_if<Device>(&source))
        return startCamera(device->id,device->fps,device->size);
    if (const auto *video=std::get_if<Video>(&source))
        return startVideo(video->path,video->fallbackFps);
    if (const auto *synthetic=std::get_if<Synthetic>(&source))
        return startSynthetic(synthetic->fps);
    return OperationResult::UnsupportedSource;
}
void CameraOpenCv::startTimer(int fps)
{
    const int captureInterval=std::max(1,int(std::round(1000./std::clamp(fps,1,1000))));
    m_frameCounter=0;
    m_timerCap->start(captureInterval);
}

CameraOpenCv::OperationResult CameraOpenCv::startCamera(int id, int fps, QSize size)
{
    return runInCameraThread([this,id,fps,size]{
        stopInThread();
#ifdef Q_OS_LINUX
        constexpr auto backend = cv::CAP_V4L2;
#else
        constexpr auto backend = cv::CAP_ANY;
#endif
        if (!m_cap.open(id,backend)) {
            emit captureError(tr("Не удалось открыть камеру %1").arg(id));
            return false;
        }
#ifdef Q_OS_LINUX
        // Монохромные Arducam на Jetson.
        m_cap.set(cv::CAP_PROP_FOURCC,cv::VideoWriter::fourcc('G','R','E','Y'));
#endif
        m_cap.set(cv::CAP_PROP_FRAME_WIDTH,size.width());
        m_cap.set(cv::CAP_PROP_FRAME_HEIGHT,size.height());
        if (!m_cap.set(cv::CAP_PROP_FPS,fps))
            qInfo() << "Camera" << id << "uses driver FPS, requested" << fps;
        m_cap.set(cv::CAP_PROP_BUFFERSIZE,1);
        m_mode=Mode::Camera;
        startTimer(fps);
        return true;
    });
}

CameraOpenCv::OperationResult CameraOpenCv::startVideo(const QString &path, int fps)
{
    return runInCameraThread([this,path,fps]{
        stopInThread();
        if (!m_cap.open(path.toStdString())) {
            emit captureError("Cannot open video");
            return false;
        }
        const double sourceFps=m_cap.get(cv::CAP_PROP_FPS);
        m_mode=Mode::Video;
        startTimer(std::isfinite(sourceFps) && sourceFps>=1 && sourceFps<=1000
                       ? int(std::round(sourceFps)) : fps);
        return true;
    });
}

CameraOpenCv::OperationResult CameraOpenCv::startSynthetic(int fps)
{
    return runInCameraThread([this,fps]{
        stopInThread();
        m_mode=Mode::Synthetic;
        startTimer(fps);
        return true;
    });
}
void CameraOpenCv::stopInThread()
{
    m_timerCap->stop();
    m_cap.release();
    m_mode=Mode::Stopped;
}
CameraOpenCv::OperationResult CameraOpenCv::stopCamera()
{
    return runInCameraThread([this]{stopInThread(); return true;});
}
void CameraOpenCv::captureCameraFrame()
{
    try {
        cv::Mat image;
        if (m_mode==Mode::Synthetic)
            image=WeildSynthetic::frame(4*std::sin(m_frameCounter*.02),20,6,
                                       m_frameCounter%240 < 232,unsigned(m_frameCounter+1));
        else if (m_mode==Mode::Stopped) return;
        else if (!m_cap.read(image) || image.empty()) {
            bool video=m_mode==Mode::Video;
            stopInThread();
            if (video) emit sourceFinished(); else emit captureError("Camera read failed");
            return;
        }
        const auto timestampNs = std::chrono::duration_cast<std::chrono::nanoseconds>(
            std::chrono::steady_clock::now().time_since_epoch()).count();
        emit frameCaptured(image,timestampNs);
        if (isSignalConnected(QMetaMethod::fromSignal(&CameraOpenCv::frameCap))) emit frameCap(image.clone());
        ++m_frameCounter;
    }
    catch (const cv::Exception &e) {
        stopInThread();
        emit captureError(QString::fromUtf8(e.what()));
    }
}
