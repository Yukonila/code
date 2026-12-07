#include "modbus_tcp.h"
#include <QDebug>

ModbusTcp::ModbusTcp(QObject *parent) : QObject(parent)
{
    connect(&m_socket, &QTcpSocket::readyRead, this, &ModbusTcp::onReadyRead);
    connect(&m_socket, &QTcpSocket::connected, this, &ModbusTcp::onConnected);
}

void ModbusTcp::connectToServer(const QString &ip, quint16 port)
{
    m_socket.connectToHost(ip, port);
    if (!m_socket.waitForConnected(3000))
    {
        emit errorOccurred("连接失败: " + m_socket.errorString());
    }
}

void ModbusTcp::readHoldingRegisters(quint8 unitId, quint16 startAddr, quint16 count)
{
    m_transactionId++; // 每次请求事务号+1

    QByteArray frame;
    // 1. MBAP 头 (7 bytes)
    frame.append((char)(m_transactionId >> 8));
    frame.append((char)(m_transactionId & 0xFF));
    frame.append((char)0x00); // 协议标识符
    frame.append((char)0x00);
    frame.append((char)0x00);   // 长度高字节，后续填充
    frame.append((char)0x06);   // 长度低字节，PDU长度固定为6
    frame.append((char)unitId); // 单元标识符

    // 2. PDU (功能码 + 数据)
    frame.append((char)0x03); // 功能码 03
    frame.append((char)(startAddr >> 8));
    frame.append((char)(startAddr & 0xFF));
    frame.append((char)(count >> 8));
    frame.append((char)(count & 0xFF));

    qDebug() << "TCP 发送请求:" << frame.toHex(' ');
    m_socket.write(frame);
}

void ModbusTcp::onConnected()
{
    qDebug() << "TCP 连接成功！";
}

void ModbusTcp::onReadyRead()
{
    m_buffer.append(m_socket.readAll());
    qDebug() << "TCP 原始收到:" << m_buffer.toHex(' ');

    // TCP 半包处理：至少需要 9 字节（MBAP 7字节 + 功能码 1字节 + 字节数 1字节）
    while (m_buffer.size() >= 9)
    {
        // 解析 MBAP 头
        quint16 protocolId = ((quint8)m_buffer[2] << 8) | (quint8)m_buffer[3];
        if (protocolId != 0x0000)
        { // 协议号不对，说明数据错乱
            m_buffer.clear();
            emit errorOccurred("协议标识符错误");
            return;
        }

        // 长度字段在 MBAP 的第 4、5 字节（索引为 4 和 5）
        quint16 length = ((quint8)m_buffer[4] << 8) | (quint8)m_buffer[5];
        int totalFrameLen = 6 + length; // 6 是前面固定部分，length 包含后面的单元号+PDU

        if (m_buffer.size() < totalFrameLen)
        {
            // 说明是半包，直接退出 while，等待下一次 readyRead
            return;
        }

        // 到这里说明收到完整一帧
        quint8 unitId = (quint8)m_buffer[6];
        quint8 funcCode = (quint8)m_buffer[7];

        if (funcCode & 0x80)
        {
            qDebug() << "收到异常响应，异常码:" << (quint8)m_buffer[8];
        }
        else if (funcCode == 0x03)
        {
            quint8 byteCount = (quint8)m_buffer[8];
            QList<quint16> regs;
            for (int i = 0; i < byteCount; i += 2)
            {
                quint16 val = ((quint8)m_buffer[9 + i] << 8) | (quint8)m_buffer[9 + i + 1];
                regs.append(val);
            }
            emit registersRead(unitId, regs);
        }

        // 剔除已处理的一帧，继续处理后面的粘包
        m_buffer.remove(0, totalFrameLen);
    }
}