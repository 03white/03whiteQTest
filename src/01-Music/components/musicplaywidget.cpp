#include"musicplaywidget.h"
/*
@class:NowPlayingCover
*/
namespace MusicPlayWidget{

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
        hoverPainter.drawPixmap(this->rect(),*hoverPixmap_);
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

/*
@class:PlayIconButton
*/
PlayIconButton::PlayIconButton(const QString &iconPath,const QString &iconHint,QWidget *parent)
            :iconHint_(iconHint)
            ,hovered_(false)
            ,QPushButton(parent)
{
    QSvgRenderer renderer;
    renderer.load(iconPath);
    QSize size = renderer.defaultSize();
    lovePixmap_ =std::make_unique<QPixmap>(size);
    lovePixmap_->fill(Qt::transparent);
    QPainter painter(lovePixmap_.get());
    painter.setRenderHints(QPainter::Antialiasing);
    renderer.render(&painter);//将图标写入iconImg(QPixmap)？
    iconHWRatio_ = lovePixmap_->height() / lovePixmap_->width();
}

void PlayIconButton::paintEvent(QPaintEvent *event){
    resize(width(),width()*iconHWRatio_);
    QPainter pixmapPainter(this);
    pixmapPainter.setRenderHints(QPainter::Antialiasing);
    pixmapPainter.drawPixmap((width()-lovePixmap_->width())/2,(height()-lovePixmap_->height())/2,*lovePixmap_);
}

void PlayIconButton::enterEvent(QEnterEvent *event){



}

void PlayIconButton::leaveEvent(QEvent *event){


}

/*
@class:ScrollTextWidget
*/
ScrollTextWidget:: ScrollTextWidget(const QString &text,QWidget *parent)
                    :QWidget(parent)
                    ,text_(text)
                    ,scrollPos_(0)
                    ,scrollSpeed_(2)
                    ,state_(ScrollState::Init)
{
    timer_=new QTimer(this);
    connect(timer_,&QTimer::timeout,this,&ScrollTextWidget::updateScroll);
    timer_->start(100);
     QTimer::singleShot(0, this, &ScrollTextWidget::updateScrollState);
}

void ScrollTextWidget::setText(const QString &text){
    text_=text;
}

void ScrollTextWidget::setScrollSpeed(int speed){
    scrollSpeed_=speed;
}

void ScrollTextWidget::paintEvent(QPaintEvent *event){
    Q_UNUSED(event);//消除警告
    QPainter textPainter(this);
    textPainter.setRenderHints(QPainter::Antialiasing);
    QFont font=textPainter.font();
    font.setPointSize(10);
    textPainter.setFont(font);
    textPainter.setPen(palette().color(QPalette::WindowText));
    QRect textRect=rect();//文本绘制的矩形边界区域
    textRect.setLeft(scrollPos_);
    textPainter.drawText(textRect, Qt::AlignLeft | Qt::AlignVCenter, text_);
}

void ScrollTextWidget::updateScrollState(){
    QFontMetrics fm(font());
    int textWidth = fm.horizontalAdvance(text_);
    int widgetWidth = width();
    if(textWidth>widgetWidth){
        if(state_==ScrollState::Init){
            state_=ScrollState::RightToLeft;
        }else{
            if(state_==ScrollState::RightToLeft&&scrollPos_+textWidth<widgetWidth){
                   // 进入暂停状态
                state_ = ScrollState::Pause;
                QTimer::singleShot(1000, this, [this]() {
                    state_ = ScrollState::LeftToRight;
                });
            }else if(state_==ScrollState::LeftToRight&&scrollPos_>0){
                state_ = ScrollState::Pause;
                QTimer::singleShot(1000, this, [this]() {
                state_ = ScrollState::RightToLeft;
                });
            }
        }
    }else{
        state_=ScrollState::Pause;
    }
}

void ScrollTextWidget::updateScroll(){
    if(state_==ScrollState::Pause)return;
    QFontMetrics fm(font());
    int textWidth = fm.horizontalAdvance(text_);
    int widgetWidth = width();
    switch(state_){
        case ScrollState::LeftToRight:{
            scrollPos_+=scrollSpeed_;
            updateScrollState();
            break;
        }
        case ScrollState::RightToLeft:{
            scrollPos_-=scrollSpeed_;
            updateScrollState();
            break;
        }
        default:
        break;
    }
    update();
}

/*
@class:MusicPlayWidget
*/
MusicPlayWidget::MusicPlayWidget(NowPlayingCover*npc,ScrollTextWidget*stw,QWidget*parent)
    : QWidget(parent)
    , mainLayout_(new QHBoxLayout(this))
    , rightLayout_(new QVBoxLayout())
    , rbLayout_(new QHBoxLayout())
{
    mainLayout_->setSpacing(10);
    rightLayout_->setSpacing(15);
    rbLayout_->setAlignment(Qt::AlignLeft);
    mainLayout_->addWidget(npc);
    npc->setParent(this);
    mainLayout_->addLayout(rightLayout_);
    rightLayout_->addWidget(stw);
    stw->setParent(this);
    rightLayout_->addLayout(rbLayout_);
}

void MusicPlayWidget::addItem(StrokeHoverButton *btn){
    rbLayout_->addWidget(btn);
    btn->setParent(this);
}


}
