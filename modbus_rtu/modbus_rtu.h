#ifndef MODBUS_RTU_H
#define MODBUS_RTU_H

#include <QObject>
#include <QSerialPort>
#include <QByteArray>
#include <QDebug>

class ModbusRtu : public QObject
{
    Q_OBJECT
public:
    explicit ModbusRtu(QObject *parent = nullptr);
    bool openPort(const QString &portName);
    void readHoldingRegisters(quint8 slaveId, quint16 startAddr, quint16 count);

signals:
    void registersRead(quint8 slaveId, QList<quint16> values);
    void errorOccurred(const QString &msg);

private slots:
    void onReadyRead();

private:
    QSerialPort m_serial;
    QByteArray m_buffer;
    // 标准 CRC16 计算
    quint16 calculateCRC(const QByteArray &data);
};

#endif // MODBUS_RTU_H