#include <QApplication>
#include "custom_gauge.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    CustomGauge gauge;
    gauge.resize(200, 300); // 模拟一个竖长条的仪表盘
    gauge.show();
    return app.exec();
}