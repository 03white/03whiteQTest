#include"songMenuSingleSelect.h"
namespace SongMenu{
/*SongMenuSingleSelect*/

/*************
public method 
*************/
//constructor
SongMenuSingleSelectItem::SongMenuSingleSelectItem(QString text,qint32 radius,QWidget *parent)
                                                    : text_(text)
                                                    , radius_(radius)
                                                    , QPushButton(parent)
{

}
//setter
void SongMenuSingleSelectItem::setSelected(bool selected){
    selected_=selected;
    update();
}
/*************
protected method (event virtual method)
*************/
//event method
void SongMenuSingleSelectItem::paintEvent(QPaintEvent *event){
    //绘制背景色
    QPainter bgPainter(this);
    bgPainter.setRenderHints(QPainter::Antialiasing);
    bgPainter.setPen(Qt::NoPen);
    bgPainter.setBrush(bgColor_);
    bgPainter.drawRect(this->rect());
    //绘制文字
    const double textLeftRatio=0.4;
    const double textTopBottomRatio=0.25;
    int textLeftMargin=static_cast<int>(height()*textLeftRatio);
    int textTopBottomMargin=static_cast<int>(height()*textTopBottomRatio);
    int textLeft=textLeftMargin;
    QRect textRect(textLeft,0,width()-textLeft,height());
    QPainter textPainter(this);
    textPainter.setRenderHints(QPainter::Antialiasing | QPainter::SmoothPixmapTransform);
    QFont font = textPainter.font();
    font.setFamily("Microsoft YaHei"); 
    textPainter.setFont(font);
    textPainter.drawText(textRect, Qt::AlignLeft | Qt::AlignVCenter, text_);
}

void SongMenuSingleSelectItem::enterEvent(QEnterEvent *event){
    if(!selected_){
        bgColor_=hoverColor_;
        update();
    }
}

void SongMenuSingleSelectItem::leaveEvent(QEvent *event){
    if(!selected_){
        bgColor_=defaultColor_;
        update();
    }
}

/*TextButton*/

/*************
public method 
*************/
 //constructor
TextButton::TextButton(QString text,QWidget *parent)
                      : text_(text)
                      , QPushButton(parent)
{
    int fontSize = static_cast<int>(height() * 0.4);  // 按钮高度的85%
    font_.setPixelSize(fontSize);
    font_.setFamily("Microsoft YaHei"); 

    // 设置颜色 - 浅灰色到黑色
    defaultColor_ = QColor(180, 180, 180);  // 浅灰色
    hoveredColor_ = Qt::black;              // 纯黑色
    textColor_ = defaultColor_;
}
/*************
protected method (event virtual method)
*************/
//event method
void TextButton::paintEvent(QPaintEvent *event){
    //绘制背景
    QPainter bgPainter(this);
    bgPainter.setRenderHints(QPainter::Antialiasing);
    bgPainter.setPen(Qt::NoPen);
    bgPainter.setBrush(QColor(0,0,0,0));
    bgPainter.drawRect(this->rect());
    //绘制文字
    QPainter textPainter(this);
    textPainter.setRenderHints(QPainter::Antialiasing);
    textPainter.setFont(font_);
    textPainter.setPen(textColor_);
    textPainter.drawText(rect(),Qt::AlignLeft | Qt::AlignVCenter, text_);
}

void TextButton::enterEvent(QEnterEvent *event){
    textColor_=hoveredColor_;
    update();
}

void TextButton::leaveEvent(QEvent *event){
    textColor_=defaultColor_;
    update();
}

/*IconButton*/
/*************
public method 
*************/

//constructor
IconButton::IconButton(QString svgPath,QWidget *parent)
                    : QPushButton(parent)
{
    if(!svgPath.isEmpty()){
       //读取并解析svg数据
        QSvgRenderer render;
        render.load(svgPath);
        QSize size=render.defaultSize();
        iconPixmap_=std::make_unique<QPixmap>(size);
        iconPixmap_->fill(Qt::transparent);
        QPainter painter(iconPixmap_.get());//paintdevice is iconPixmap_
        painter.setRenderHints(QPainter::Antialiasing);
        render.render(&painter);
        widgetRatio_=size.width()/size.height();
    }
}
/*************
protected method (event virtual method)
*************/
//event method
void IconButton::paintEvent(QPaintEvent *event){
    QPainter bgPainter(this);
    bgPainter.setRenderHints(QPainter::Antialiasing);
    bgPainter.setPen(Qt::NoPen);
    bgPainter.setBrush(QColor(0,0,0,0));
    bgPainter.drawRect(this->rect());

    QPainter pixmapPainter(this);
    

}

void IconButton::enterEvent(QEnterEvent *event){



}

void IconButton::leaveEvent(QEvent *event){




}





















}











