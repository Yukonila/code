#ifndef MQTT_CLIENT_H
#define MQTT_CLIENT_H

#include <QObject>
#include <QMqttClient>

class MqttClient : public QObject
{
    Q_OBJECT
public:
    explicit MqttClient(QObject *parent = nullptr);

    void connectToBroker(const QString &host, quint16 port, const QString &clientId);
    void publishMessage(const QString &topic, const QByteArray &payload);
    void subscribeTopic(const QString &topic);

signals:
    void connected();
    void disconnected();
    void messageArrived(const QString &topic, const QByteArray &payload);
    void errorOccurred(const QString &msg);

private:
    QMqttClient *m_client = nullptr;
};

#endif // MQTT_CLIENT_H