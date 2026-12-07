#ifndef WORKER_H
#define WORKER_H

#include <QObject>

class QTimer;

class Worker : public QObject
{
    Q_OBJECT
public:
    explicit Worker(QObject *parent = nullptr);

public slots:
    void start();
    void stop();

signals:
    void numberReady(int value);

private slots:
    void tick();

private:
    QTimer *m_timer = nullptr;
    int m_count = 0;
};

#endif // WORKER_H