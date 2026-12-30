/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 5.15.13
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QAction>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QDoubleSpinBox>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenu>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QSplitter>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QTabWidget>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>
#include <apcamera/easyimageview.h>
#include <weild_processor/weildprofileview.h>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QAction *actionCamera0;
    QAction *actionCamera1;
    QAction *actionCamera2;
    QAction *actionCamera3;
    QAction *actionZero_Position_mode;
    QAction *actionSet_zero_position;
    QWidget *centralwidget;
    QVBoxLayout *verticalLayout;
    QSplitter *splitter_2;
    QSplitter *splitter;
    EasyImageView *m_camViw;
    QWidget *profilePanel;
    QVBoxLayout *verticalLayout_2;
    WeildProfileView *m_navView;
    QWidget *widget;
    QGridLayout *gridLayout;
    QCheckBox *cb_TubeCorrect;
    QLabel *label_4;
    QLineEdit *le_TubeDiametr;
    QLabel *label_8;
    QLabel *label;
    QDoubleSpinBox *spinBox_ScanOffset;
    QLabel *label_5;
    QLineEdit *le_Offset;
    QLabel *label_11;
    QTabWidget *tabWidget;
    QMenuBar *menubar;
    QMenu *menuCamera;
    QMenu *menuCalibration;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName(QString::fromUtf8("MainWindow"));
        MainWindow->resize(697, 508);
        QFont font;
        font.setPointSize(12);
        MainWindow->setFont(font);
        actionCamera0 = new QAction(MainWindow);
        actionCamera0->setObjectName(QString::fromUtf8("actionCamera0"));
        actionCamera0->setCheckable(true);
        actionCamera1 = new QAction(MainWindow);
        actionCamera1->setObjectName(QString::fromUtf8("actionCamera1"));
        actionCamera1->setCheckable(true);
        actionCamera2 = new QAction(MainWindow);
        actionCamera2->setObjectName(QString::fromUtf8("actionCamera2"));
        actionCamera2->setCheckable(true);
        actionCamera3 = new QAction(MainWindow);
        actionCamera3->setObjectName(QString::fromUtf8("actionCamera3"));
        actionCamera3->setCheckable(true);
        actionZero_Position_mode = new QAction(MainWindow);
        actionZero_Position_mode->setObjectName(QString::fromUtf8("actionZero_Position_mode"));
        actionSet_zero_position = new QAction(MainWindow);
        actionSet_zero_position->setObjectName(QString::fromUtf8("actionSet_zero_position"));
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName(QString::fromUtf8("centralwidget"));
        verticalLayout = new QVBoxLayout(centralwidget);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        splitter_2 = new QSplitter(centralwidget);
        splitter_2->setObjectName(QString::fromUtf8("splitter_2"));
        splitter_2->setOrientation(Qt::Orientation::Vertical);
        splitter = new QSplitter(splitter_2);
        splitter->setObjectName(QString::fromUtf8("splitter"));
        splitter->setOrientation(Qt::Orientation::Horizontal);
        m_camViw = new EasyImageView(splitter);
        m_camViw->setObjectName(QString::fromUtf8("m_camViw"));
        QSizePolicy sizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(m_camViw->sizePolicy().hasHeightForWidth());
        m_camViw->setSizePolicy(sizePolicy);
        m_camViw->setMinimumSize(QSize(150, 0));
        splitter->addWidget(m_camViw);
        profilePanel = new QWidget(splitter);
        profilePanel->setObjectName(QString::fromUtf8("profilePanel"));
        verticalLayout_2 = new QVBoxLayout(profilePanel);
        verticalLayout_2->setObjectName(QString::fromUtf8("verticalLayout_2"));
        verticalLayout_2->setContentsMargins(0, 0, 0, 0);
        m_navView = new WeildProfileView(profilePanel);
        m_navView->setObjectName(QString::fromUtf8("m_navView"));

        verticalLayout_2->addWidget(m_navView);

        widget = new QWidget(profilePanel);
        widget->setObjectName(QString::fromUtf8("widget"));
        widget->setMaximumSize(QSize(16777215, 140));
        gridLayout = new QGridLayout(widget);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        cb_TubeCorrect = new QCheckBox(widget);
        cb_TubeCorrect->setObjectName(QString::fromUtf8("cb_TubeCorrect"));

        gridLayout->addWidget(cb_TubeCorrect, 0, 0, 1, 2);

        label_4 = new QLabel(widget);
        label_4->setObjectName(QString::fromUtf8("label_4"));

        gridLayout->addWidget(label_4, 1, 0, 1, 1);

        le_TubeDiametr = new QLineEdit(widget);
        le_TubeDiametr->setObjectName(QString::fromUtf8("le_TubeDiametr"));

        gridLayout->addWidget(le_TubeDiametr, 1, 1, 1, 1);

        label_8 = new QLabel(widget);
        label_8->setObjectName(QString::fromUtf8("label_8"));

        gridLayout->addWidget(label_8, 1, 2, 1, 1);

        label = new QLabel(widget);
        label->setObjectName(QString::fromUtf8("label"));

        gridLayout->addWidget(label, 1, 3, 1, 1);

        spinBox_ScanOffset = new QDoubleSpinBox(widget);
        spinBox_ScanOffset->setObjectName(QString::fromUtf8("spinBox_ScanOffset"));
        spinBox_ScanOffset->setMinimumSize(QSize(80, 28));
        spinBox_ScanOffset->setMinimum(-20.000000000000000);
        spinBox_ScanOffset->setMaximum(20.000000000000000);
        spinBox_ScanOffset->setSingleStep(0.500000000000000);

        gridLayout->addWidget(spinBox_ScanOffset, 1, 4, 1, 1);

        label_5 = new QLabel(widget);
        label_5->setObjectName(QString::fromUtf8("label_5"));

        gridLayout->addWidget(label_5, 2, 0, 1, 1);

        le_Offset = new QLineEdit(widget);
        le_Offset->setObjectName(QString::fromUtf8("le_Offset"));

        gridLayout->addWidget(le_Offset, 2, 1, 1, 1);

        label_11 = new QLabel(widget);
        label_11->setObjectName(QString::fromUtf8("label_11"));

        gridLayout->addWidget(label_11, 2, 2, 1, 1);


        verticalLayout_2->addWidget(widget);

        splitter->addWidget(profilePanel);
        splitter_2->addWidget(splitter);
        tabWidget = new QTabWidget(splitter_2);
        tabWidget->setObjectName(QString::fromUtf8("tabWidget"));
        tabWidget->setMaximumSize(QSize(16777215, 300));
        splitter_2->addWidget(tabWidget);

        verticalLayout->addWidget(splitter_2);

        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName(QString::fromUtf8("menubar"));
        menubar->setGeometry(QRect(0, 0, 697, 27));
        menuCamera = new QMenu(menubar);
        menuCamera->setObjectName(QString::fromUtf8("menuCamera"));
        menuCalibration = new QMenu(menubar);
        menuCalibration->setObjectName(QString::fromUtf8("menuCalibration"));
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName(QString::fromUtf8("statusbar"));
        MainWindow->setStatusBar(statusbar);

        menubar->addAction(menuCamera->menuAction());
        menubar->addAction(menuCalibration->menuAction());
        menuCamera->addAction(actionCamera0);
        menuCamera->addAction(actionCamera1);
        menuCamera->addAction(actionCamera2);
        menuCamera->addAction(actionCamera3);
        menuCalibration->addAction(actionZero_Position_mode);
        menuCalibration->addAction(actionSet_zero_position);

        retranslateUi(MainWindow);

        tabWidget->setCurrentIndex(-1);


        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "MainWindow", nullptr));
        actionCamera0->setText(QCoreApplication::translate("MainWindow", "Camera0", nullptr));
        actionCamera1->setText(QCoreApplication::translate("MainWindow", "Camera1", nullptr));
        actionCamera2->setText(QCoreApplication::translate("MainWindow", "Camera2", nullptr));
        actionCamera3->setText(QCoreApplication::translate("MainWindow", "Camera3", nullptr));
        actionZero_Position_mode->setText(QCoreApplication::translate("MainWindow", "Zero Position mode", nullptr));
        actionSet_zero_position->setText(QCoreApplication::translate("MainWindow", "Set zero position", nullptr));
        cb_TubeCorrect->setText(QCoreApplication::translate("MainWindow", "Tube Correct", nullptr));
        label_4->setText(QCoreApplication::translate("MainWindow", "Tube Diametr:", nullptr));
        le_TubeDiametr->setText(QCoreApplication::translate("MainWindow", "420", nullptr));
        label_8->setText(QCoreApplication::translate("MainWindow", "mm", nullptr));
        label->setText(QCoreApplication::translate("MainWindow", "TextLabel", nullptr));
        label_5->setText(QCoreApplication::translate("MainWindow", "Offset:", nullptr));
        le_Offset->setText(QCoreApplication::translate("MainWindow", "0", nullptr));
        label_11->setText(QCoreApplication::translate("MainWindow", "mm", nullptr));
        menuCamera->setTitle(QCoreApplication::translate("MainWindow", "Camera", nullptr));
        menuCalibration->setTitle(QCoreApplication::translate("MainWindow", "Calibration", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
