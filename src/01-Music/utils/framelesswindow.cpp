#include "framelesswindow.h"
FramelessWindow::FramelessWindow(QWidget *parent) : QWidget(parent)
{
    setAttribute(Qt::WA_TranslucentBackground);
    setWindowFlags(Qt::FramelessWindowHint);
    resize(1039, 685);
    setMinimumSize(400, 300);
}

void FramelessWindow::setCornerRadius(int radius)
{
    m_cornerRadius = radius;
    update(); // 触发重绘
}

void FramelessWindow::setBackgroundColor(const QColor &color)
{
    m_backgroundColor = color;
    update();
}

void FramelessWindow::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        dragPos = event->globalPosition().toPoint() - frameGeometry().topLeft();
        dragging = true;
    }
}

void FramelessWindow::mouseMoveEvent(QMouseEvent *event)
{
    if (dragging && (event->buttons() & Qt::LeftButton)) {
        move(event->globalPosition().toPoint() - dragPos);
    }
}

void FramelessWindow::mouseReleaseEvent(QMouseEvent *event)
{
    Q_UNUSED(event);
    dragging = false;
}

void FramelessWindow::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    const int shadowMargin = 10;
    QRectF bgRect(shadowMargin, shadowMargin,
                  width() - 2 * shadowMargin,
                  height() - 2 * shadowMargin);
    QRectF shadowRect = bgRect.translated(0, m_shadowOffset);
    painter.setPen(Qt::NoPen);
    painter.setBrush(m_shadowColor);
    painter.drawRoundedRect(shadowRect, m_cornerRadius, m_cornerRadius);

    painter.setBrush(m_backgroundColor);
    painter.drawRoundedRect(bgRect, m_cornerRadius, m_cornerRadius);

    painter.setBrush(Qt::NoBrush);
    QPen borderPen(QColor(255, 255, 255, 180), 0.5);
    painter.setPen(borderPen);
    painter.drawRoundedRect(bgRect.adjusted(0.5, 0.5, -0.5, -0.5),
                            m_cornerRadius - 0.5, m_cornerRadius - 0.5);
}

void FramelessWindow::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);
    update();
}
