#include "strokehoverbutton.h"
/*************
public method 
*************/
namespace MusicPlayWidget{
//constructor
StrokeHoverButton::StrokeHoverButton(QString iconPath,QColor hoverColor,QWidget *parent):
     hoverColor_(hoverColor)
    ,isHovered_(false)
    ,QPushButton(parent)
{
    //读取并解析svg数据
    QSvgRenderer render;
    render.load(iconPath);
    QSize size=render.defaultSize();
    iconPixmap_=std::make_unique<QPixmap>(size);
    iconPixmap_->fill(Qt::transparent);
    QPainter painter(iconPixmap_.get());//paintdevice is iconPixmap_
    painter.setRenderHints(QPainter::Antialiasing);
    render.render(&painter);
    widgetRatio_=size.width()/size.height();
}

/*************
protected method (event virtual method)
*************/
 //event methods
void StrokeHoverButton::paintEvent(QPaintEvent*event){
    Q_UNUSED(event);
    resize(height() / widgetRatio_, height());//适配图标，调整按钮size
    QPainter pixmapPainter(this);
    pixmapPainter.setRenderHints(QPainter::Antialiasing);
    if (!iconPixmap_->isNull()) { 
        if (isHovered_) {
            QImage image = iconPixmap_->toImage();
            image = image.convertToFormat(QImage::Format_ARGB32);
            
            for (int y = 0; y < image.height(); ++y) {
                for (int x = 0; x < image.width(); ++x) {
                    QRgb pixel = image.pixel(x, y);//获取对应像素
                    QColor color = QColor::fromRgba(pixel);//获取像素颜色rgba分量
                    
                    if (color.alpha() > 0) {
                        // 判断是否是白色（可以根据需要调整阈值）
                        bool isWhite = 
                            color.red() > 240 && 
                            color.green() > 240 && 
                            color.blue() > 240;
                        
                        if (!isWhite) {
                            // 非白色像素变成绿色，保持原有透明度
                            image.setPixel(x, y, qRgba(hoverColor_.red(),hoverColor_.green(),hoverColor_.blue(), color.alpha()));
                        }
                        // 白色像素保持不变
                    }
                }
            }
            pixmapPainter.drawPixmap(0,0,width(),height(), QPixmap::fromImage(image));
        } else {
            pixmapPainter.drawPixmap(0,0,width(),height(), *iconPixmap_);
        }
    }
    
}

void StrokeHoverButton::enterEvent(QEnterEvent *event){
    Q_UNUSED(event);
    isHovered_=true;
    update();
}

void StrokeHoverButton::leaveEvent(QEvent *event){
    Q_UNUSED(event);
    isHovered_=false;
    update();
}

}
