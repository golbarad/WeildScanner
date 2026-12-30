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
    const auto quitOption = QStringLiteral("--quit-after-ms=");
    for (const auto &arg : a.arguments()) {
        if (arg.startsWith(quitOption)) {
            bool ok = false;
            const int ms = arg.mid(quitOption.size()).toInt(&ok);
            if (!ok || ms < 0) return 2;
            QTimer::singleShot(ms, &a, &QCoreApplication::quit);
        }
    }
    return QApplication::exec();
}
