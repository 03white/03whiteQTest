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
                                                    , selected_(false)
                                                    , bgColor_(defaultColor_)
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
     if(selected_){
        bgColor_=selectedColor_;    
    }else{
        if(bgColor_==selectedColor_){//如果是切换单选按钮而非悬浮
            bgColor_=defaultColor_;
        }
    }
    //绘制背景色
    QPainter bgPainter(this);
    bgPainter.setRenderHints(QPainter::Antialiasing);
    bgPainter.setPen(Qt::NoPen);
    bgPainter.setBrush(bgColor_);
    bgPainter.drawRoundedRect(this->rect(),radius_,radius_);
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
/*SongMenuSingleSelectHeader*/
/*************
public method 
*************/
SongMenuSingleSelectHeader::SongMenuSingleSelectHeader(QString prompt,QWidget *parent)
                            : promptButton_(new TextButton(prompt,this))
                            , layout_(new QHBoxLayout(this))
                            , QWidget(parent)
{
    layout_->addWidget(promptButton_);
}

void SongMenuSingleSelectHeader::addButton(MusicPlayWidget::StrokeHoverButton *button){
    layout_->addWidget(button);
}

/*SongMenuSingleSelectGroup*/
/*************
public method 
*************/
SongMenuSingleSelectGroup::SongMenuSingleSelectGroup(QString headerPrompt,QWidget *parent):QWidget(parent){
    layout_=new QVBoxLayout(this);
    layout_->setContentsMargins(0,0,0,0);
    layout_->setSpacing(10);
    layout_->setAlignment(Qt::AlignTop);
    header_=new SongMenuSingleSelectHeader(headerPrompt,this);
    layout_->addWidget(header_);
}

void SongMenuSingleSelectGroup::addItem(SongMenuSingleSelectItem*singleSelect){
    songMenuSingleSelectList_.push_back(singleSelect);
    layout_->addWidget(singleSelect);
    connect(singleSelect,&SongMenuSingleSelectItem::clicked,this,&SongMenuSingleSelectGroup::onItemClicked);
}

/*************
private slots 
*************/
void SongMenuSingleSelectGroup::onItemClicked(){
SongMenuSingleSelectItem* clickedItem = qobject_cast<SongMenuSingleSelectItem*>(sender());//槽函数直接获取信号对象
    
    if (!clickedItem) return;
    if (clickedItem == currentSelectedItem_) return;
    if (currentSelectedItem_) {
        currentSelectedItem_->setSelected(false);
    }
    clickedItem->setSelected(true);
    currentSelectedItem_ = clickedItem;
}











}











