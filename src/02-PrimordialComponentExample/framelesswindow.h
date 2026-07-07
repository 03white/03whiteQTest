#ifndef FRAMELESSWINDOW_H
#define FRAMELESSWINDOW_H
#include<QWidget>
#include<QPainter>
class FramelessWindow:public QWidget{
    Q_OBJECT
public:
    explicit FramelessWindow(QWidget *parent=nullptr,qint32 radius=10);
protected:
    void paintEvent(QPaintEvent *event)override;
     // 鼠标事件处理
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    // 调整窗口大小
    void resizeEvent(QResizeEvent *event) override;
private:
    qint32 m_radius;
    QPoint m_dragPosition;      // 拖拽起始点
    bool m_isDragging;          // 是否正在拖拽
    bool m_isResizing;          // 是否正在调整大小
    int m_resizeMargin;         // 边缘检测范围
    Qt::Edges m_resizeEdge;     // 当前调整的边缘
};
#endif