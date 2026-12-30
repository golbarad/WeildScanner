#pragma once

#include <QObject>
#include <QTimer>
#include <utility>

// Run on the receiver's event loop, even when called from its own thread.
template<typename Function>
bool postToThread(QObject *receiver, Function &&function)
{
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    return QMetaObject::invokeMethod(receiver, std::forward<Function>(function), Qt::QueuedConnection);
#else
    QTimer::singleShot(0, receiver, std::forward<Function>(function));
    return true;
#endif
}
