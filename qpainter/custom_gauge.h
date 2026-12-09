#ifndef CUSTOM_GAUGE_H
#define CUSTOM_GAUGE_H

#include <QWidget>
#include <QTimer>

class CustomGauge : public QWidget
{
    Q_OBJECT
public:
    explicit CustomGauge(QWidget *parent = nullptr);

protected:
    // 绘制事件入口
    void paintEvent(QPaintEvent *event) override;

private:
    int m_value = 0; // 当前数据 0-100
    QTimer *m_timer;
};

#endif // CUSTOM_GAUGE_H