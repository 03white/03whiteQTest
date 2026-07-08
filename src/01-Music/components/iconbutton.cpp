#include"iconbutton.h"
// IconButton 的实现
IconButton::IconButton(QString iconPath, QString alternateIconPath, QString hint, int r, QWidget* parent):
    customIcon(iconPath, hint, r, parent),
    anoImag(nullptr),
    useMainIcon(true),
    mainIconPath(iconPath),
    alternateIconPath(alternateIconPath)
{
    if (!alternateIconPath.isEmpty()) {
        loadAlternateIcon();
    }
}

IconButton::IconButton(const QPixmap &icon, const QPixmap &alternateIcon, QString hint, int r, QWidget* parent):
    customIcon(icon, hint, r, parent),
    anoImag(new QPixmap(alternateIcon)),
    useMainIcon(true)
{
}

void IconButton::loadAlternateIcon(){
    // SVG 模式：创建备用渲染器（不再转为位图）
    if (!alternateIconPath.isEmpty()) {
        if (altSvgRenderer_) {
            delete altSvgRenderer_;
        }
        altSvgRenderer_ = new QSvgRenderer(alternateIconPath, this);
    }
}

void IconButton::setAlternateIcon(const QString &iconPath){
    alternateIconPath = iconPath;
    loadAlternateIcon();
    update();
}

void IconButton::setAlternateIcon(const QPixmap &icon){
    if (anoImag) {
        delete anoImag;
    }
    anoImag = new QPixmap(icon);
    update();
}

void IconButton::toggleIcons(){
    if (svgRenderer_ && altSvgRenderer_ && altSvgRenderer_->isValid()) {
        // SVG 模式：交换两个渲染器，customIcon::paintEvent 自动画新的
        std::swap(svgRenderer_, altSvgRenderer_);
        useMainIcon = !useMainIcon;
        update();
    } else if (anoImag && !anoImag->isNull()) {
        // 位图模式：交换位图指针（向后兼容）
        QPixmap* temp = iconImg;
        iconImg = anoImag;
        anoImag = temp;
        useMainIcon = !useMainIcon;
        update();
    }
}

void IconButton::mousePressEvent(QMouseEvent *event){
    if (event->button() == Qt::LeftButton) {
        toggleIcons(); // 切换图标
        emit clicked(); // 通知外部：按钮被点击了
    }
}
//防止自动调用父类mouseReleaseEvent，导致图标变大
void IconButton::mouseReleaseEvent(QMouseEvent *event){

}
// 不再需要重写paintEvent！
// Qt会自动使用customIcon::paintEvent，它会绘制当前的iconImg