#include "FramelessWindow.h"
#include <QPainter>
#include <QMouseEvent>
#include <QApplication>
#include <QCursor>

FramelessWindow::FramelessWindow(QWidget *parent,qint32 radius) : QWidget(parent),m_radius(radius) {
    // 设置无边框和透明背景
    setWindowFlags(Qt::FramelessWindowHint);
    setAttribute(Qt::WA_TranslucentBackground);
    
    // 初始化变量
    m_isDragging = false;
    m_isResizing = false;
    m_resizeMargin = 10;  // 边缘检测范围（像素）
    m_resizeEdge = Qt::Edges();  // 空边缘
    // 设置鼠标追踪，这样即使不按下鼠标也能检测到移动
    setMouseTracking(true);
    // 设置最小尺寸
    setMinimumSize(200, 150);
}

void FramelessWindow::paintEvent(QPaintEvent *event) {
    Q_UNUSED(event);
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);
    painter.setBrush(QColor(255, 255, 255, 255));
    painter.setPen(Qt::NoPen);
    painter.drawRoundedRect(rect(), m_radius, m_radius);
}

void FramelessWindow::mousePressEvent(QMouseEvent *event) {
    if (event->button() == Qt::LeftButton) {
        // 检查是否在边缘（用于调整大小）
        QPoint pos = event->pos();
        int x = pos.x();
        int y = pos.y();
        int w = width();
        int h = height();
        
        m_resizeEdge = Qt::Edges();
        m_isResizing = false;
        
        // 检测边缘
        if (x <= m_resizeMargin) m_resizeEdge |= Qt::LeftEdge;
        if (x >= w - m_resizeMargin) m_resizeEdge |= Qt::RightEdge;
        if (y <= m_resizeMargin) m_resizeEdge |= Qt::TopEdge;
        if (y >= h - m_resizeMargin) m_resizeEdge |= Qt::BottomEdge;
        
        if (m_resizeEdge) {
            // 如果在边缘，开始调整大小
            m_isResizing = true;
            m_dragPosition = event->globalPos();
        } else {
            // 如果在内部，开始拖拽
            m_isDragging = true;
            m_dragPosition = event->globalPos();
        }
    }
}

void FramelessWindow::mouseMoveEvent(QMouseEvent *event) {
    QPoint pos = event->pos();
    
    if (m_isResizing) {
        // 调整窗口大小
        QRect newGeometry = geometry();
        QPoint globalPos = event->globalPos();
        
        if (m_resizeEdge & Qt::LeftEdge) {
            newGeometry.setLeft(globalPos.x());
        }
        if (m_resizeEdge & Qt::RightEdge) {
            newGeometry.setRight(globalPos.x());
        }
        if (m_resizeEdge & Qt::TopEdge) {
            newGeometry.setTop(globalPos.y());
        }
        if (m_resizeEdge & Qt::BottomEdge) {
            newGeometry.setBottom(globalPos.y());
        }
        
        // 检查最小尺寸
        if (newGeometry.width() < minimumWidth()) {
            if (m_resizeEdge & Qt::LeftEdge) {
                newGeometry.setLeft(newGeometry.right() - minimumWidth());
            } else {
                newGeometry.setWidth(minimumWidth());
            }
        }
        if (newGeometry.height() < minimumHeight()) {
            if (m_resizeEdge & Qt::TopEdge) {
                newGeometry.setTop(newGeometry.bottom() - minimumHeight());
            } else {
                newGeometry.setHeight(minimumHeight());
            }
        }
        
        setGeometry(newGeometry);
        
    } else if (m_isDragging) {
       // 拖拽窗口 - 使用全局坐标
        QPoint globalPos = event->globalPos();
        QPoint delta = globalPos - m_dragPosition;
        move(this->pos() + delta);  // 修复：使用 pos() 而不是 pos
        m_dragPosition = globalPos;
        
    } else {
        // 更新鼠标形状（根据位置）
        int x = pos.x();
        int y = pos.y();
        int w = width();
        int h = height();
        
        bool onLeft = x <= m_resizeMargin;
        bool onRight = x >= w - m_resizeMargin;
        bool onTop = y <= m_resizeMargin;
        bool onBottom = y >= h - m_resizeMargin;
        
        // 根据边缘位置设置不同的鼠标形状
        if ((onLeft && onTop) || (onRight && onBottom)) {
            setCursor(Qt::SizeFDiagCursor);  // 左上-右下
        } else if ((onRight && onTop) || (onLeft && onBottom)) {
            setCursor(Qt::SizeBDiagCursor);  // 右上-左下
        } else if (onLeft || onRight) {
            setCursor(Qt::SizeHorCursor);    // 水平
        } else if (onTop || onBottom) {
            setCursor(Qt::SizeVerCursor);    // 垂直
        } else {
            setCursor(Qt::ArrowCursor);      // 默认箭头
        }
    }
}

void FramelessWindow::mouseReleaseEvent(QMouseEvent *event) {
    if (event->button() == Qt::LeftButton) {
        m_isDragging = false;
        m_isResizing = false;
    }
}

void FramelessWindow::resizeEvent(QResizeEvent *event) {
    QWidget::resizeEvent(event);
    // 调整大小时可以在这里添加一些处理
    // 比如更新内部布局等
    update();
}