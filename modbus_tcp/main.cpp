#include <QApplication>
#include <QVBoxLayout>
#include <QWidget>
#include <QTimer>
#include "qcustomplot.h"
#include "modbus_tcp.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    // 1. 界面准备
    QWidget window;
    auto *layout = new QVBoxLayout(&window);
    auto *customPlot = new QCustomPlot(&window);
    layout->addWidget(customPlot);
    window.resize(800, 600);
    window.show();

    // 2. 初始化 QCustomPlot
    customPlot->addGraph();                       // 添加一条线
    customPlot->graph(0)->setPen(QPen(Qt::blue)); // 设置颜色
    customPlot->xAxis->setLabel("时间 (t)");
    customPlot->yAxis->setLabel("寄存器值");
    customPlot->yAxis->setRange(0, 30000); // 根据你的模拟值 22136，设置 Y 轴范围
    customPlot->xAxis->setRange(0, 50);    // 初始 X 轴范围

    // 3. 初始化 Modbus TCP 采集器
    ModbusTcp master;
    master.connectToServer("127.0.0.1", 1502);

    // 4. 核心逻辑：收到数据 -> 更新曲线
    int timeCounter = 0;
    QObject::connect(&master, &ModbusTcp::registersRead, [&](quint8 unitId, QList<quint16> regs)
                     {
        if (regs.size() >= 2) {
            timeCounter++;
            // 取第一个寄存器（0x1234 = 4660）作为 Y 轴数据
            double yValue = regs[0]; 
            
            // 添加数据点 (x, y)
            customPlot->graph(0)->addData(timeCounter, yValue);
            
            // 如果是 3σ 预警，你就在这里算：如果 yValue 偏离均值超过 3 倍标准差，就画个红点或者报警
            
            // 设置 X 轴跟着滚动
            customPlot->xAxis->setRange(timeCounter, 50, Qt::AlignRight);
            
            // 重绘
            customPlot->replot();
        } });

    // 5. 定时器：每 500ms 自动发一次请求
    QTimer timer;
    QObject::connect(&timer, &QTimer::timeout, [&]()
                     { master.readHoldingRegisters(1, 0x0000, 2); });
    timer.start(500);

    return app.exec();
}