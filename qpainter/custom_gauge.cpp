#include "custom_gauge.h"
#include <QPainter>
#include <QPaintEvent>
#include <QDebug>
#include <QRandomGenerator>

CustomGauge::CustomGauge(QWidget *parent) : QWidget(parent)
{
    // 性能优化 1：声明背景不透明，Qt 就不需要去画背后的东西，提升渲染性能
    setAttribute(Qt::WA_OpaquePaintEvent);

    // 性能优化 2：开启双缓冲（默认是开启的，但可以显式确认）
    setAttribute(Qt::WA_PaintOnScreen, false);

    m_timer = new QTimer(this);
    connect(m_timer, &QTimer::timeout, [this]()
            {
        m_value = QRandomGenerator::global()->bounded(0, 100);
        
        // 性能优化 3：局部刷新！
        // 如果直接调 update()，整个控件都会重绘。
        // 如果数据只影响中间区域，传入一个 QRect 只刷新那一块。
        update(); });
    m_timer->start(500);
}

void CustomGauge::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);

    QPainter painter(this);

    // 性能优化 4：开启抗锯齿（让线条平滑），但会消耗一点性能，静态图开，极高频动态图看情况
    painter.setRenderHint(QPainter::Antialiasing);

    int w = width();
    int h = height();

    // 1. 画背景（画个圆角深色底）
    painter.setPen(Qt::NoPen);
    painter.setBrush(QColor(40, 44, 52));
    painter.drawRoundedRect(0, 0, w, h, 10, 10);

    // 2. 核心：坐标映射（数据 -> 像素）
    // 假设我们的数据范围是 0~100。
    // 我们希望底部的 10% 留白，顶部的 10% 留白，中间 80% 是绘制区。
    int padding = h * 0.1;
    int drawHeight = h - padding * 2;

    // 计算当前值对应的高度（注意：Y轴向下，所以要用底部减去数据高度）
    // 假设 m_value = 50，则它应该占 drawHeight 的 50%
    int barHeight = (m_value / 100.0) * drawHeight;
    int barY = h - padding - barHeight; // 柱子的顶部的 Y 坐标

    // 3. 画柱状图（带渐变色）
    QLinearGradient gradient(0, barY, 0, h - padding);
    gradient.setColorAt(0, QColor(0, 160, 233)); // 顶部亮蓝
    gradient.setColorAt(1, QColor(0, 100, 180)); // 底部深蓝

    painter.setBrush(gradient);
    // 柱子宽度占一半，居中
    int barWidth = w * 0.5;
    int barX = (w - barWidth) / 2;
    painter.drawRect(barX, barY, barWidth, barHeight);

    // 4. 画文字
    painter.setPen(Qt::white);
    QFont font = painter.font();
    font.setPointSize(16);
    font.setBold(true);
    painter.setFont(font);

    // 文字居中显示在柱子上方
    QString text = QString::number(m_value);
    QRect textRect(0, barY - 30, w, 30);
    painter.drawText(textRect, Qt::AlignHCenter | Qt::AlignBottom, text);
}