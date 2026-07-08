#include"customIcon.h"

customIcon::customIcon(QString iconPath, QString hint, int r, QWidget *parent):
    QPushButton(parent),
    radius(r),
    iconHint(hint)
{
    // 不再渲染到固定尺寸的位图，而是缓存 QSvgRenderer，
    // paintEvent 时直接矢量渲染到目标尺寸，彻底消除锯齿
    svgRenderer_ = new QSvgRenderer(iconPath, this);
    if (svgRenderer_->isValid()) {
        QSize size = svgRenderer_->defaultSize();
        widgetRatio = size.height() / (qreal)size.width();
    }
    bgColor = defaultColor;
}

customIcon::customIcon(const QPixmap &icon, QString hint, int r, QWidget *parent):
    QPushButton(parent),
    radius(r),
    iconHint(hint){
    iconImg = new QPixmap(icon);

    widgetRatio = iconImg->height() / iconImg->width();
    bgColor = defaultColor;
}

void customIcon::paintEvent(QPaintEvent *event){
    resize(height() / widgetRatio, height());//适配图标，调整按钮size

    QPainter bgPainter(this);
    bgPainter.setRenderHints(QPainter::Antialiasing);
    bgPainter.setPen(Qt::NoPen); //没有边框
    bgPainter.setBrush(bgColor); //填充色
    bgPainter.drawRoundedRect(this->rect(), radius, radius);

    QPainter iconPainter(this);
    iconPainter.setRenderHints(QPainter::Antialiasing);
    iconPainter.translate(width() / 2, height() / 2);
    iconPainter.rotate(rotation);
    iconPainter.translate(-width() / 2, -height() / 2);

    int w = iconSizeRate * width();
    int h = iconSizeRate * height();
    QRectF targetRect(width() / 2 - w / 2, height() / 2 - h / 2, w, h);

    if (svgRenderer_ && svgRenderer_->isValid()) {
        // SVG 模式：每次 paint 都从矢量渲染到当前实际尺寸 → 无锯齿
        svgRenderer_->render(&iconPainter, targetRect);
    } else if (iconImg) {
        // 位图模式：向后兼容（QPMap 构造函数进来的）
        iconPainter.drawPixmap(targetRect.toRect(), *iconImg);
    }
}

void customIcon::enterEvent(QEnterEvent *event){
    bgColor = hoverColor;
    update();
}

void customIcon::leaveEvent(QEvent *event){
    bgColor = defaultColor;
    update();
}

void customIcon::mousePressEvent(QMouseEvent *event){
    emit clicked();
    setFocus();
    iconSizeRate -= 0.1;
    update();
}

void customIcon::mouseReleaseEvent(QMouseEvent *event){
    iconSizeRate += 0.1;
    update();
}
