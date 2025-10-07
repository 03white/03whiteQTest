#ifndef CIRCULARBUTTON_H
#define CIRCULARBUTTON_H

#include <QPushButton>
#include <QPainter>
#include <QColor>
#include <QPen>
#include <QBrush>
#include <QFont>
#include <QMouseEvent>
#include <QEvent>

class CircularButton : public QPushButton
{
    Q_OBJECT

public:
    enum IconType {
        PlayIcon,      // 播放图标 (三角形)
        PauseIcon,     // 暂停图标 (两条竖线)
        NoIcon         // 无图标
    };

    explicit CircularButton(QWidget *parent = nullptr);
    explicit CircularButton(const QString &text, QWidget *parent = nullptr);
    ~CircularButton();

    QSize sizeHint() const override;

    // 设置颜色方法
    void setNormalColor(const QColor &color);
    void setHoverColor(const QColor &color);
    void setPressedColor(const QColor &color);
    void setTextColor(const QColor &color);
    void setIconColor(const QColor &color);

    // 图标相关方法
    void setIconType(IconType type);
    IconType iconType() const { return m_iconType; }

protected:
    void paintEvent(QPaintEvent *event) override;
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    void enterEvent(QEnterEvent *event) override;
#else
    void enterEvent(QEvent *event) override;
#endif
    void leaveEvent(QEvent *event) override;

private:
    void drawPlayIcon(QPainter &painter, const QRect &rect);
    void drawPauseIcon(QPainter &painter, const QRect &rect);

    QColor m_normalColor;
    QColor m_hoverColor;
    QColor m_pressedColor;
    QColor m_textColor;
    QColor m_iconColor;
    IconType m_iconType;
};

#endif // CIRCULARBUTTON_H