#include "mainwindow.h"

#include <QApplication>
#include <QLocale>
#include <QTranslator>
#include <QTimer>
#include <QFontDatabase>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    a.setOrganizationName("Kropus");
    a.setApplicationName("WeildScanner");

    QTranslator translator;
    const QStringList uiLanguages = QLocale::system().uiLanguages();
    for (const QString &locale : uiLanguages) {
        const QString baseName = "WeildScanner_" + QLocale(locale).name();
        if (translator.load(":/i18n/" + baseName)) {
            a.installTranslator(&translator);
            break;
        }
    }
    MainWindow w;
    w.show();
    return QApplication::exec();
}


//gst-launch-1.0 -v   v4l2src device=/dev/video0 io-mode=mmap   ! 'video/x-raw,format=GRAY8,width=1600,height=1300'   ! videoconvert   ! ximagesink sync=false
