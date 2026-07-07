#include "searchBox.h"
SearchBox::SearchBox(qint32 radius,QWidget *parent)
                    : QWidget(parent)
                    , hovered_(false)
                    , radius_(radius)
                    , layout_(new QHBoxLayout(this))
                    , searchbtn_(new MusicPlayWidget::StrokeHoverButton(":icons/searchBox.svg"))
{
    int fontSize = static_cast<int>(height() * 0.4);  // 按钮高度的85%
    font_.setPixelSize(fontSize);
    font_.setFamily("Microsoft YaHei"); 
}

void SearchBox::paintEvent(QPaintEvent *event){
    QPainter bgPainter(this);
    bgPainter.setRenderHints(QPainter::Antialiasing);
    bgPainter.setPen(Qt::NoPen); //没有边框
    bgPainter.setBrush(QColor("#e0e5df")); //填充色
    bgPainter.drawRoundedRect(this->rect(), radius_, radius_);
    if(!hovered_){
        QPainter textPainter(this);
        textPainter.setRenderHints(QPainter::Antialiasing);
        textPainter.setFont(font_);
        textPainter.setPen(QColor("#808280"));
        textPainter.drawText(rect(),Qt::AlignCenter | Qt::AlignVCenter, tips_);
    }
}

void SearchBox::enterEvent(QEnterEvent *event){
    Q_UNUSED(event);
    hovered_=true;
    update();
}

void SearchBox::leaveEvent(QEvent *event){
    hovered_=false;
    update();
}