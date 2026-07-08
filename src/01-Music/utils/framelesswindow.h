#pragma once
#include <QApplication>
#include <QWidget>
#include <QMouseEvent>
#include <QPainter>
#include <QPainterPath>

class FramelessWindow : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(int cornerRadius READ cornerRadius WRITE setCornerRadius)
    Q_PROPERTY(QColor backgroundColor READ backgroundColor WRITE setBackgroundColor)

public:
    FramelessWindow(QWidget *parent = nullptr);
    int cornerRadius() const { return m_cornerRadius; }
    void setCornerRadius(int radius);
    QColor backgroundColor() const { return m_backgroundColor; }
    void setBackgroundColor(const QColor &color);
protected:
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void paintEvent(QPaintEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;
private:
    QPoint dragPos;
    bool dragging = false;
    int m_cornerRadius = 12;              // 默认圆角 12px
    QColor m_backgroundColor{245, 245, 245}; // 默认浅灰背景
    QColor m_shadowColor{0, 0, 0, 40};       // 阴影颜色，默认半透明黑
    int m_shadowBlur = 15;                    // 阴影模糊半径
    int m_shadowOffset = 2;                   // 阴影偏移
};
