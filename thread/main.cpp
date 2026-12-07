#include <QApplication>
#include <QLabel>
#include <QPushButton>
#include <QSlider>
#include <QVBoxLayout>
#include <QWidget>
#include <QThread>
#include <QTimer>
#include <QDebug>

#include "worker.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    QWidget w;
    auto *lay = new QVBoxLayout(&w);
    auto *label = new QLabel("waiting", &w);
    auto *slider = new QSlider(Qt::Horizontal, &w);
    auto *btn = new QPushButton("start", &w);

    slider->setRange(0, 100);
    lay->addWidget(label);
    lay->addWidget(slider);
    lay->addWidget(btn);

    auto *thread = new QThread;
    auto *worker = new Worker;
    worker->moveToThread(thread);

    QObject::connect(thread, &QThread::started, worker, &Worker::start);
    QObject::connect(thread, &QThread::finished, worker, &QObject::deleteLater);

    QObject::connect(worker, &Worker::numberReady, label, [label](int value)
                     { label->setText(QString::number(value)); });

    bool running = false;
    QObject::connect(btn, &QPushButton::clicked, btn, [&]()
                     {
        if(!running)
        {
            thread->start();
            running = true;
            QMetaObject::invokeMethod(worker, "start", Qt::QueuedConnection);
            btn->setText("stop");
        }else
            {
                QMetaObject::invokeMethod(worker, "stop", Qt::QueuedConnection);
                btn->setText("start");
            running=false;
        } });

    QTimer uitimer;
    int dir = 1;
    QObject::connect(&uitimer, &QTimer::timeout, slider, [&]
                     { slider->setValue(slider->value() + dir * 2);
                        if(slider->value()>=100) dir=-1;
                        if(slider->value()<=0) dir=1; });
    uitimer.start(50);
    QObject::connect(&app, &QCoreApplication::aboutToQuit, thread, [&]()
                     { if (thread->isRunning()) { thread->quit(); 
                    thread->wait();
                    delete thread;
        } });

    w.resize(320, 180);
    w.show();
    return app.exec();
}