#include "mainwindow.h"
#include <QApplication>
#include <QPushButton>
#include <QFormLayout>
#include <QLineEdit>
#include <QTabWidget>
#include <QStatusBar>
#include <QTest>
#include <QTimer>
#include <iostream>
#include <stdexcept>

int main(int argc, char **argv) {
    QApplication app(argc, argv);
    MainWindow window;
    window.show();
    auto *pool = window.findChild<WeildProcessingPool *>();
    QDoubleSpinBox *editor = nullptr;
    QPushButton *apply = nullptr;
    for (auto *button : window.findChildren<QPushButton *>())
        if (button->text() == QString::fromUtf8("Применить параметры")) apply = button;
    for (auto *form : window.findChildren<QFormLayout *>()) {
        auto *item = form->itemAt(0, QFormLayout::FieldRole);
        if (item && qobject_cast<QDoubleSpinBox *>(item->widget()))
            editor = qobject_cast<QDoubleSpinBox *>(item->widget());
    }
    if (!pool || !editor || !apply) return 2;
    for (auto *tabs : window.findChildren<QTabWidget *>())
        for (int i=0; i<tabs->count(); ++i)
            if (tabs->tabText(i) == QString::fromUtf8("Параметры шва")) tabs->setCurrentIndex(i);
    QApplication::processEvents();
    auto change = [&](int value) {
        auto *text = editor->findChild<QLineEdit *>();
        text->setFocus();
        text->selectAll();
        QTest::keyClicks(text, std::to_string(value).c_str());
        QTest::mouseClick(apply, Qt::LeftButton);
        QApplication::processEvents();
        std::cerr << "APPLY " << value << " -> " << pool->parameters().maxSaturatedWidth << '\n';
        if (pool->parameters().maxSaturatedWidth != value) throw std::runtime_error("button did not apply");
    };
    auto measure = [&] {
        cv::Mat frame(96,96,CV_8UC1,cv::Scalar(0));
        frame.rowRange(45,48).setTo(255);
        QEventLoop loop;
        int points = -1;
        auto conn = QObject::connect(pool, &WeildProcessingPool::measurementReady, &loop,
            [&](WeildDetect::Result r) { if (!r.overlay.empty()) {points=int(r.laserPixels.size()); loop.quit();} });
        QTimer::singleShot(3000,&loop,&QEventLoop::quit);
        pool->submitFrame(frame,1);
        loop.exec();
        QObject::disconnect(conn);
        return points;
    };
    try {
        change(1);
        const int rejected=measure();
        change(9);
        const int accepted=measure();
        std::cerr << "POINTS " << rejected << " -> " << accepted << '\n';
        if (rejected != 0 || accepted != 96) throw std::runtime_error("worker did not apply");
        std::cerr << "PASS button -> pool -> worker\n";
    } catch (const std::exception &e) { std::cerr << e.what() << '\n'; return 1; }
}
