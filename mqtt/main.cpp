#include <QApplication>
#include <QWidget>
#include <QVBoxLayout>
#include <QPushButton>
#include <QLineEdit>
#include <QTextEdit>
#include "mqtt_client.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    QWidget w;
    auto *lay = new QVBoxLayout(&w);

    auto *topicEdit = new QLineEdit("test/topic", &w);
    auto *payloadEdit = new QLineEdit("hello from Qt", &w);
    auto *logEdit = new QTextEdit(&w);
    logEdit->setReadOnly(true);
    auto *pubBtn = new QPushButton("发布", &w);
    auto *subBtn = new QPushButton("订阅", &w);

    lay->addWidget(topicEdit);
    lay->addWidget(payloadEdit);
    lay->addWidget(pubBtn);
    lay->addWidget(subBtn);
    lay->addWidget(logEdit);

    MqttClient mqtt;
    mqtt.connectToBroker("127.0.0.1", 1883, "qt_demo_client");

    QObject::connect(&mqtt, &MqttClient::connected, [&]()
                     { logEdit->append(">>> 已连接到 Broker"); });

    QObject::connect(&mqtt, &MqttClient::messageArrived, [&](const QString &topic, const QByteArray &payload)
                     { logEdit->append(QString("收到 [%1] %2").arg(topic, QString::fromUtf8(payload))); });

    QObject::connect(pubBtn, &QPushButton::clicked, [&]()
                     {
        mqtt.publishMessage(topicEdit->text(), payloadEdit->text().toUtf8());
        logEdit->append("已发布: " + payloadEdit->text()); });

    QObject::connect(subBtn, &QPushButton::clicked, [&]()
                     {
        mqtt.subscribeTopic(topicEdit->text());
        logEdit->append("已订阅: " + topicEdit->text()); });

    w.resize(480, 360);
    w.show();
    return app.exec();
}