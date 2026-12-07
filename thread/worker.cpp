#include "worker.h"
#include <QThread>
#include <QTimer>
#include <QDebug>

Worker::Worker(QObject *parent) : QObject(parent) {}

void Worker::start()
{
    if (!m_timer)
    {
        m_timer = new QTimer(this);
        m_timer->setInterval(100);
        connect(m_timer, &QTimer::timeout, this, &Worker::tick);
    }
    m_timer->start(500);
}

void Worker::stop()
{
    if (m_timer)
        m_timer->stop();
}

void Worker::tick()
{
    QThread::msleep(300);
    emit numberReady(++m_count);
}