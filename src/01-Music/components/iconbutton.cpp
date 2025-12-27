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
    if (!alternateIconPath.isEmpty()) {
        QSvgRenderer renderer;
        if (renderer.load(alternateIconPath)) {
            QSize size = renderer.defaultSize();
            if (anoImag) {
                delete anoImag;
            }
            anoImag = new QPixmap(size);
            anoImag->fill(Qt::transparent);
            QPainter painter(anoImag);
            painter.setRenderHint(QPainter::Antialiasing);
            renderer.render(&painter);
        }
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
    if (anoImag && !anoImag->isNull()) {
        // 交换图标指针 - 这是关键！
        QPixmap* temp = iconImg;
        iconImg = anoImag;
        anoImag = temp;
        
        useMainIcon = !useMainIcon;
        update(); // 触发重绘
    }
}

void IconButton::mousePressEvent(QMouseEvent *event){
    if (event->button() == Qt::LeftButton) {
        toggleIcons(); // 切换图标
    }
}
//防止自动调用父类mouseReleaseEvent，导致图标变大
void IconButton::mouseReleaseEvent(QMouseEvent *event){

}
// 不再需要重写paintEvent！
// Qt会自动使用customIcon::paintEvent，它会绘制当前的iconImg