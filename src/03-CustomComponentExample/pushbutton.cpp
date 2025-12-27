#include "pushbutton.h"

CircularButton::CircularButton(QWidget *parent)
    : QPushButton(parent)
{
    setFixedSize(100, 100);
    setCheckable(true);
    setCursor(Qt::PointingHandCursor);
    
    // 初始化默认颜色
    m_normalColor = QColor(0, 210, 75);
    m_hoverColor = QColor(0, 210, 75);
    m_pressedColor = QColor(60, 110, 210);
    m_textColor = Qt::white;
    m_iconColor = Qt::white;
    m_iconType = NoIcon;
}

CircularButton::CircularButton(const QString &text, QWidget *parent)
    : CircularButton(parent)
{
    setText(text);
}

CircularButton::~CircularButton()
{
}

QSize CircularButton::sizeHint() const
{
    return QSize(100, 100);
}

void CircularButton::setNormalColor(const QColor &color)
{
    m_normalColor = color;
    update();
}

void CircularButton::setHoverColor(const QColor &color)
{
    m_hoverColor = color;
    update();
}

void CircularButton::setPressedColor(const QColor &color)
{
    m_pressedColor = color;
    update();
}

void CircularButton::setTextColor(const QColor &color)
{
    m_textColor = color;
    update();
}

void CircularButton::setIconColor(const QColor &color)
{
    m_iconColor = color;
    update();
}

void CircularButton::setIconType(IconType type)
{
    m_iconType = type;
    update();
}

void CircularButton::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    
    // 根据按钮状态选择颜色
    QColor color;
    if (isDown()) {
        color = m_pressedColor;
    } else if (underMouse()) {
        color = m_hoverColor;
    } else {
        color = m_normalColor;
    }
    
    // 绘制圆形背景
    painter.setPen(Qt::NoPen);
    painter.setBrush(QBrush(color));
    
    // 绘制圆形，直径取宽高的最小值
    int diameter = qMin(width(), height());
    int radius = diameter / 2;
    int center_x = width() / 2;
    int center_y = height() / 2;
    
    painter.drawEllipse(center_x - radius, center_y - radius, diameter, diameter);
    
    // 绘制图标或文字
    if (m_iconType != NoIcon) {
        // 计算图标区域（稍微小一点，留出边距）
        QRect iconRect = rect().adjusted(20, 20, -20, -20);
        
        painter.setPen(Qt::NoPen);
        painter.setBrush(QBrush(m_iconColor));
        
        switch (m_iconType) {
        case PlayIcon:
            drawPlayIcon(painter, iconRect);
            break;
        case PauseIcon:
            drawPauseIcon(painter, iconRect);
            break;
        case NoIcon:
            break;
        }
    } else if (!text().isEmpty()) {
        // 绘制文字
        painter.setPen(QPen(m_textColor));
        QFont font;
        font.setBold(true);
        painter.setFont(font);
        painter.drawText(rect(), Qt::AlignCenter, text());
    }
}

void CircularButton::drawPlayIcon(QPainter &painter, const QRect &rect)
{
    // 绘制三角形播放图标
    QPolygonF triangle;
    triangle << QPointF(rect.left(), rect.top())
             << QPointF(rect.left(), rect.bottom())
             << QPointF(rect.right(), rect.center().y());
    
    painter.drawPolygon(triangle);
}

void CircularButton::drawPauseIcon(QPainter &painter, const QRect &rect)
{
    // 绘制暂停图标（两条竖线）
    int barWidth = rect.width() / 6;
    int gap = barWidth;
    
    // 左竖条
    QRect leftBar(rect.left(), rect.top(), barWidth, rect.height());
    painter.drawRect(leftBar);
    
    // 右竖条
    QRect rightBar(rect.right() - barWidth, rect.top(), barWidth, rect.height());
    painter.drawRect(rightBar);
}

#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
void CircularButton::enterEvent(QEnterEvent *event)
#else
void CircularButton::enterEvent(QEvent *event)
#endif
{
    Q_UNUSED(event);
    update();
}

void CircularButton::leaveEvent(QEvent *event)
{
    Q_UNUSED(event);
    update();
}