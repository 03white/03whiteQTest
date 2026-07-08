#include "strokehoverbutton.h"

namespace MusicPlayWidget {

// ============ 构造 ============

StrokeHoverButton::StrokeHoverButton(QString iconPath, QColor hoverColor, QWidget *parent)
    : hoverColor_(hoverColor)
    , isHovered_(false)
    , QPushButton(parent)
{
    // 不再渲染到固定尺寸位图，而是缓存 QSvgRenderer
    svgRenderer_ = new QSvgRenderer(iconPath, this);
    if (svgRenderer_->isValid()) {
        QSize size = svgRenderer_->defaultSize();
        widgetRatio_ = size.width() / (qreal)size.height();
    }
}

// ============ 更换图标 ============

void StrokeHoverButton::setIconPath(const QString &iconPath)
{
    if (svgRenderer_) {
        delete svgRenderer_;
    }
    svgRenderer_ = new QSvgRenderer(iconPath, this);
    if (svgRenderer_->isValid()) {
        QSize size = svgRenderer_->defaultSize();
        widgetRatio_ = size.width() / (qreal)size.height();
    }
    update();
}

// ============ 绘制 ============

void StrokeHoverButton::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    if (!svgRenderer_ || !svgRenderer_->isValid()) return;

    // 按图标宽高比自适应按钮尺寸
    resize(height() / widgetRatio_, height());

    int w = width();
    int h = height();

    QPainter painter(this);
    painter.setRenderHints(QPainter::Antialiasing);

    if (isHovered_) {
        // 悬停态：先按实际尺寸渲染 SVG → QImage，再逐像素换色
        QImage image(w, h, QImage::Format_ARGB32);
        image.fill(Qt::transparent);

        QPainter imagePainter(&image);
        imagePainter.setRenderHints(QPainter::Antialiasing);
        svgRenderer_->render(&imagePainter, QRectF(0, 0, w, h));
        imagePainter.end();

        // 非白色像素 → hover 颜色
        for (int y = 0; y < image.height(); ++y) {
            for (int x = 0; x < image.width(); ++x) {
                QRgb pixel = image.pixel(x, y);
                QColor color = QColor::fromRgba(pixel);

                if (color.alpha() > 0) {
                    bool isWhite = color.red() > 240
                                && color.green() > 240
                                && color.blue() > 240;
                    if (!isWhite) {
                        image.setPixel(x, y, qRgba(
                            hoverColor_.red(),
                            hoverColor_.green(),
                            hoverColor_.blue(),
                            color.alpha()));
                    }
                }
            }
        }
        painter.drawImage(0, 0, image);
    } else {
        // 普通态：直接矢量渲染，无锯齿
        svgRenderer_->render(&painter, QRectF(0, 0, w, h));
    }
}

// ============ 悬停事件 ============

void StrokeHoverButton::enterEvent(QEnterEvent *event)
{
    Q_UNUSED(event);
    isHovered_ = true;
    update();
}

void StrokeHoverButton::leaveEvent(QEvent *event)
{
    Q_UNUSED(event);
    isHovered_ = false;
    update();
}

} // namespace MusicPlayWidget
