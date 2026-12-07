#ifndef MODBUS_TCP_H
#define MODBUS_TCP_H

#include <QObject>
#include <QTcpSocket>
#include <QByteArray>
#include <QList>

class ModbusTcp : public QObject
{
    Q_OBJECT
public:
    explicit ModbusTcp(QObject *parent = nullptr);
    void connectToServer(const QString &ip, quint16 port);
    void readHoldingRegisters(quint8 unitId, quint16 startAddr, quint16 count);

signals:
    void registersRead(quint8 unitId, QList<quint16> values);
    void errorOccurred(const QString &msg);

private slots:
    void onReadyRead();
    void onConnected();

private:
    QTcpSocket m_socket;
    QByteArray m_buffer;
    quint16 m_transactionId = 0; // 事务号自增，用于匹配请求与响应
};

#endif // MODBUS_TCP_H