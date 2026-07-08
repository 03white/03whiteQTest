#include "selectitems.h"

/* ============ NavItem ============ */

NavItem::NavItem(QWidget *parent)
    : SelectableItem(parent) {}

NavItem::NavItem(const QString &svgPath, const QString &text, QWidget *parent)
    : SelectableItem(parent)
    , svgPath_(svgPath)
    , text_(text)
{
    init();
}

void NavItem::paintEvent(QPaintEvent *event)
{
    SelectableItem::paintEvent(event);

    if (width() <= 0 || height() <= 0) return;

    const double iconTopBottomRatio = 0.30;
    const double iconLeftRatio = 0.4;
    const double iconTextSpacingRatio = 0.4;
    int iconTopBottomMargin = static_cast<int>(height() * iconTopBottomRatio);
    int iconLeftMargin = static_cast<int>(height() * iconLeftRatio);
    int iconTextSpacing = static_cast<int>(height() * iconTextSpacingRatio);
    int iconSize = height() - 2 * iconTopBottomMargin;

    // 画图标
    QPainter pixmapPainter(this);
    pixmapPainter.setRenderHints(QPainter::Antialiasing | QPainter::SmoothPixmapTransform);
    pixmapPainter.drawPixmap(iconLeftMargin, iconTopBottomMargin,
                             iconSize, iconSize, *svgPixmap_);

    // 画文字 — 与图标同样的垂直边距，避免文字被裁剪
    int textLeft = iconLeftMargin + iconSize + iconTextSpacing;
    int textWidth = width() - textLeft;
    if (textWidth <= 0) return;

    QRect textRect(textLeft, iconTopBottomMargin,
                   textWidth, height() - 2 * iconTopBottomMargin);
    QPainter textPainter(this);
    textPainter.setRenderHints(QPainter::Antialiasing | QPainter::SmoothPixmapTransform);
    QFont font = textPainter.font();
    int fontSize = static_cast<int>(iconSize * 0.80);
    font.setPixelSize(fontSize);
    font.setFamily("Microsoft YaHei");
    textPainter.setFont(font);
    textPainter.setPen(QColor("#333333"));
    textPainter.drawText(textRect, Qt::AlignLeft | Qt::AlignVCenter, text_);
}

void NavItem::init()
{
    if (!text_.isEmpty()) {
        setText(text_);
    }
    if (!svgPath_.isEmpty()) {
        QSvgRenderer renderer;
        renderer.load(svgPath_);
        QSize size = renderer.defaultSize();
        widgetRatio_ = size.width() / size.height();
        svgPixmap_ = new QPixmap(size);
        svgPixmap_->fill(Qt::transparent);
        QPainter painter(svgPixmap_);
        painter.setRenderHints(QPainter::Antialiasing);
        renderer.render(&painter);
    }
}

/* ============ TextButton ============ */

TextButton::TextButton(QString text, QWidget *parent)
    : text_(text)
    , QPushButton(parent)
{
    int fontSize = static_cast<int>(height() * 0.4);
    font_.setPixelSize(fontSize);
    font_.setFamily("Microsoft YaHei");

    defaultColor_ = QColor(180, 180, 180);
    hoveredColor_ = Qt::black;
    textColor_ = defaultColor_;
}

void TextButton::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    QPainter bgPainter(this);
    bgPainter.setRenderHints(QPainter::Antialiasing);
    bgPainter.setPen(Qt::NoPen);
    bgPainter.setBrush(QColor(0, 0, 0, 0));
    bgPainter.drawRect(rect());

    QPainter textPainter(this);
    textPainter.setRenderHints(QPainter::Antialiasing);
    textPainter.setFont(font_);
    textPainter.setPen(textColor_);
    textPainter.drawText(rect(), Qt::AlignLeft | Qt::AlignVCenter, text_);
}

void TextButton::enterEvent(QEnterEvent *event)
{
    Q_UNUSED(event);
    textColor_ = hoveredColor_;
    update();
}

void TextButton::leaveEvent(QEvent *event)
{
    Q_UNUSED(event);
    textColor_ = defaultColor_;
    update();
}

/* ============ PlaylistItem ============ */

PlaylistItem::PlaylistItem(QString text, qint32 radius, QWidget *parent)
    : SelectableItem(parent)
    , text_(text)
{
    setRadius(radius);
    init();
}

void PlaylistItem::paintEvent(QPaintEvent *event)
{
    SelectableItem::paintEvent(event);

    if (width() <= 0 || height() <= 0) return;

    const double textLeftRatio = 0.4;
    const double textTopBottomRatio = 0.25;
    int textLeftMargin = static_cast<int>(height() * textLeftRatio);
    int textTopBottomMargin = static_cast<int>(height() * textTopBottomRatio);
    int textWidth = width() - textLeftMargin;
    if (textWidth <= 0) return;

    QRect textRect(textLeftMargin, textTopBottomMargin,
                   textWidth, height() - 2 * textTopBottomMargin);
    QPainter textPainter(this);
    textPainter.setRenderHints(QPainter::Antialiasing | QPainter::SmoothPixmapTransform);
    QFont font = textPainter.font();
    font.setFamily("Microsoft YaHei");
    textPainter.setFont(font);
    textPainter.setPen(QColor("#333333"));
    textPainter.drawText(textRect, Qt::AlignLeft | Qt::AlignVCenter, text_);
}

void PlaylistItem::init()
{
    if (!text_.isEmpty()) {
        setText(text_);
    }
}

/* ============ PlaylistHeader ============ */

PlaylistHeader::PlaylistHeader(QString prompt, QWidget *parent)
    : promptButton_(new TextButton(prompt, this))
    , layout_(new QHBoxLayout(this))
    , QWidget(parent)
{
    layout_->addWidget(promptButton_);
}

void PlaylistHeader::addButton(MusicPlayWidget::StrokeHoverButton *button)
{
    layout_->addWidget(button);
}
