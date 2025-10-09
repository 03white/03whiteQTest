#include"nowplayingcover.h"

NowPlayingCover::NowPlayingCover(const QString &songPath,const QString &hoverPath,QWidget *parent)
                                :hovered_(false)
                                ,songPixmap_(new QPixmap(songPath))
                                ,hoverPixmap_(new QPixmap(hoverPath))
                                ,QLabel(parent)
{
    setPixmap(*songPixmap_);
}

void NowPlayingCover::paintEvent(QPaintEvent*event){
    QLabel::paintEvent(event);
    if(hovered_){
        QPainter hoverPainter(this);        
        hoverPainter.setRenderHints(QPainter::Antialiasing);
    }
}

void NowPlayingCover::enterEvent(QEnterEvent*event){
    hovered_=true;
    update();
}

void NowPlayingCover::leaveEvent(QEvent*event){
    hovered_=false;
    update();
}