#include "mqtt_client.h"
#include <QDebug>

MqttClient::MqttClient(QObject *parent) : QObject(parent)
{
    m_client = new QMqttClient(this);

    // 状态变化：已连接 / 已断开
    connect(m_client, &QMqttClient::stateChanged, this, [this](QMqttClient::ClientState state)
            {
        if (state == QMqttClient::Connected) {
            qDebug() << "MQTT 已连接";
            emit connected();
        } else if (state == QMqttClient::Disconnected) {
            qDebug() << "MQTT 已断开";
            emit disconnected();
        } });

    // 核心：收到订阅主题的消息
    connect(m_client, &QMqttClient::messageReceived, this,
            [this](const QByteArray &message, const QMqttTopicName &topic)
            {
                qDebug() << "收到消息  主题:" << topic.name() << " 内容:" << message;
                emit messageArrived(topic.name(), message);
            });

    // 错误回调
    connect(m_client, &QMqttClient::errorChanged, this, [this](QMqttClient::ClientError err)
            {
        if (err != QMqttClient::NoError) {
            emit errorOccurred(QString("MQTT 错误码: %1").arg(static_cast<int>(err)));
        } });
}

void MqttClient::connectToBroker(const QString &host, quint16 port, const QString &clientId)
{
    m_client->setHostname(host);
    m_client->setPort(port);
    m_client->setClientId(clientId);
    m_client->connectToHost();
}

void MqttClient::publishMessage(const QString &topic, const QByteArray &payload)
{
    if (m_client->state() != QMqttClient::Connected)
    {
        qDebug() << "未连接，无法发布";
        return;
    }
    m_client->publish(QMqttTopicName(topic), payload);
}

void MqttClient::subscribeTopic(const QString &topic)
{
    auto sub = m_client->subscribe(QMqttTopicFilter(topic));
    if (!sub)
    {
        qDebug() << "订阅失败，检查连接状态";
    }
}