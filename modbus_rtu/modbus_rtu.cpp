#include "modbus_rtu.h"
#include <QDebug>

ModbusRtu::ModbusRtu(QObject *parent) : QObject(parent)
{
    connect(&m_serial, &QSerialPort::readyRead, this, &ModbusRtu::onReadyRead);
}

bool ModbusRtu::openPort(const QString &portName)
{
    m_serial.setPortName(portName);
    m_serial.setBaudRate(QSerialPort::Baud9600);
    m_serial.setDataBits(QSerialPort::Data8);
    m_serial.setParity(QSerialPort::NoParity);
    m_serial.setStopBits(QSerialPort::OneStop);
    return m_serial.open(QIODevice::ReadWrite);
}

// CRC16 查表法或按位计算（这里用按位计算，面试能手写）
quint16 ModbusRtu::calculateCRC(const QByteArray &data)
{
    quint16 crc = 0xFFFF;
    for (char byte : data)
    {
        crc ^= (quint8)byte;
        for (int i = 0; i < 8; i++)
        {
            if (crc & 0x0001)
            {
                crc = (crc >> 1) ^ 0xA001;
            }
            else
            {
                crc = crc >> 1;
            }
        }
    }
    return crc;
}

void ModbusRtu::readHoldingRegisters(quint8 slaveId, quint16 startAddr, quint16 count)
{
    QByteArray frame;
    frame.append(slaveId);
    frame.append((char)0x03); // 读保持寄存器
    frame.append((char)(startAddr >> 8));
    frame.append((char)(startAddr & 0xFF));
    frame.append((char)(count >> 8));
    frame.append((char)(count & 0xFF));

    quint16 crc = calculateCRC(frame);
    frame.append((char)(crc & 0xFF)); // CRC低字节
    frame.append((char)(crc >> 8));   // CRC高字节

    qDebug() << "发送请求帧(Hex):" << frame.toHex(' ');
    m_serial.write(frame);
}

void ModbusRtu::onReadyRead()
{
    m_buffer.append(m_serial.readAll());
    qDebug() << "收到原始数据:" << m_buffer.toHex(' ');

    // Modbus RTU 半包处理
    // 1. 至少需要 5 字节（地址1 + 功能码1 + 异常码1 + CRC2）或正常回复(地址1+功能码1+字节数1+数据N+CRC2)
    if (m_buffer.size() < 5)
        return;

    quint8 slaveId = (quint8)m_buffer[0];
    quint8 funcCode = (quint8)m_buffer[1];

    // 如果最高位为1，说明是异常响应 (如 0x83)
    if (funcCode & 0x80)
    {
        qDebug() << "收到 Modbus 异常响应，异常码:" << (quint8)m_buffer[2];
        m_buffer.clear();
        return;
    }

    if (funcCode == 0x03)
    {
        quint8 byteCount = (quint8)m_buffer[2];
        int totalFrameLen = 3 + byteCount + 2; // 地址+功能码+字节数+数据+Crc
        if (m_buffer.size() < totalFrameLen)
            return; // 半包，等下一次

        // 校验 CRC
        QByteArray dataToCheck = m_buffer.left(totalFrameLen - 2);
        quint16 calcCrc = calculateCRC(dataToCheck);
        quint16 recvCrc = (quint8)m_buffer[totalFrameLen - 1] << 8 | (quint8)m_buffer[totalFrameLen - 2];

        if (calcCrc != recvCrc)
        {
            qDebug() << "CRC 校验失败，丢弃该帧";
            m_buffer.remove(0, totalFrameLen);
            return;
        }

        // 解析数据
        QList<quint16> regs;
        for (int i = 0; i < byteCount; i += 2)
        {
            quint16 val = ((quint8)m_buffer[3 + i] << 8) | (quint8)m_buffer[3 + i + 1];
            regs.append(val);
        }

        emit registersRead(slaveId, regs);
        m_buffer.remove(0, totalFrameLen); // 移除已处理帧
    }
    else
    {
        m_buffer.clear(); // 不支持的功能码
    }
}