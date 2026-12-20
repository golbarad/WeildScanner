#pragma once
#include <QMainWindow>
#include <QSettings>
#include <QDoubleSpinBox>
#include <QLabel>
#include <vector>
#include "weild_processor/framesynchronizer.h"
#include "weild_processor/weildprocessingpool.h"
#include "weild_processor/weildrobotoutput.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class ICamera;
class LogTerminal;

class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent=nullptr);
    ~MainWindow() override;
    void showEvent(QShowEvent *event) override;
    void closeEvent(QCloseEvent *event) override;
public slots:
    void switchToDefCamera();
private:
    enum class CameraBackend { Stereo, OpenCv, LS2 };
    FrameSynchronizer m_frameSynchronizer;
    Ui::MainWindow *ui;
    //ICamera *m_camera=nullptr;
    WeildProcessingPool *m_weildPool=nullptr;
    WeildRobotOutput *m_robotOutput=nullptr;
    LogTerminal *m_hwTerm=nullptr;
    QLabel *m_measurement=nullptr;
    QLabel *m_sourceLabel=nullptr;
    WeildDetect::Parameters m_parameters;
    WeildDetect::Calibration m_realCalibration;
    bool m_synthetic=false;
    std::vector<std::pair<double*,QDoubleSpinBox*>> m_parameterEditors;

    //void switchToLS2();
    void stopSource();
    void startSynthetic();
    void openVideo();
    void loadCalibration();
    void saveCalibration();
    void createParameterPanel();
    void applyParameters();
    void fillParameters();
    void showMeasurement(WeildDetect::Result result);
    void report(const QString &message);
    void setCamera(ICamera *camera);
    void configureSource(bool synthetic, CameraBackend backend = CameraBackend::OpenCv);
};
