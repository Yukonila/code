#include <QCoreApplication>
#include "modbus_rtu.h"

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);

    ModbusRtu master;
    if (!master.openPort("/dev/pts/4"))
    { // 替换为你 socat 的第二个端口
        return -1;
    }

    QObject::connect(&master, &ModbusRtu::registersRead, [](quint8 slaveId, QList<quint16> regs)
                     { qDebug() << "解析成功! 从站:" << slaveId << "寄存器值:" << regs; });

    // 向从站1发起读取 0x0000 开始的2个寄存器
    master.readHoldingRegisters(1, 0x0000, 2);

    return app.exec();
}