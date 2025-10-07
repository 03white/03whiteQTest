#include"singleSelect.h"





/*SingleSelectItem*/

/*************
public method 
*************/
 //constructor
SingleSelectItem::SingleSelectItem(QWidget *parent):QPushButton(parent){}
SingleSelectItem::SingleSelectItem(const QString &svgPath, 
                                   const QString &text, 
                                   QWidget *parent)
                                   : QPushButton(parent)
                                   , svgPath_(svgPath)
                                   , text_(text)
                                   , selected_(false)
{
    init();
}
//functional method
void SingleSelectItem::setSelected(bool selected){
    selected_=selected;
    update();
}

/*************
protected method (event virtual method)
*************/
 //event methods
void SingleSelectItem::paintEvent(QPaintEvent *event){
    if(selected_){
        bgColor=selectedColor;    
    }else{
        if(bgColor==selectedColor){//如果是切换单选按钮而非悬浮
            bgColor=defaultColor;
        }
    }
    QPainter bgPainter(this);
    bgPainter.setRenderHints(QPainter::Antialiasing);
    bgPainter.setPen(Qt::NoPen);
    bgPainter.setBrush(bgColor);
    bgPainter.drawRect(this->rect());

    // 定义间距比例（可调整）
    const double iconTopBottomRatio = 0.25;  // 图标上下边距比例
    const double iconLeftRatio = 0.4;        // 图标左边距比例  
    const double iconTextSpacingRatio = 0.4; // 图标文字间距比例
    int iconTopBottomMargin = static_cast<int>(height() * iconTopBottomRatio);
    int iconLeftMargin = static_cast<int>(height() * iconLeftRatio);
    int iconTextSpacing = static_cast<int>(height() * iconTextSpacingRatio);
    int iconSize = height() - 2 * iconTopBottomMargin;

    QPainter pixmapPainter(this);
    pixmapPainter.setRenderHints(QPainter::Antialiasing | QPainter::SmoothPixmapTransform);
    int iconY = iconTopBottomMargin;
    pixmapPainter.drawPixmap(iconLeftMargin, iconY, iconSize, iconSize, *svgPixmap_);

    // 计算文本区域（从图标右侧开始）
    int textLeft = iconLeftMargin + iconSize + iconTextSpacing;
    QRect textRect(textLeft, 0, width() - textLeft, height());
    QPainter textPainter(this);
    textPainter.setRenderHints(QPainter::Antialiasing | QPainter::SmoothPixmapTransform);
    QFont font = textPainter.font();
    int fontSize = static_cast<int>(iconSize * 0.85);  // 图标大小的85%
    font.setPixelSize(fontSize);
    font.setFamily("Microsoft YaHei"); 
    textPainter.setFont(font);
    textPainter.drawText(textRect, Qt::AlignLeft | Qt::AlignVCenter, text_);
  

}

void SingleSelectItem::enterEvent(QEnterEvent *event){
    if(!selected_){
        bgColor=hoverColor;
        update();
    }

}

void SingleSelectItem::leaveEvent(QEvent *event){
    bgColor=defaultColor;
    update();
}

void SingleSelectItem::mousePressEvent(QMouseEvent *event){
    QPushButton::mousePressEvent(event);
}
/*************
private method 
*************/
void SingleSelectItem::init(){
    if(!text_.isEmpty()){
        setText(text_);
    }
    if(!svgPath_.isEmpty()){
        QSvgRenderer renderer;
        renderer.load(svgPath_);
        QSize size=renderer.defaultSize();
        widgetRatio=size.width()/size.height();//图标的宽高比
        svgPixmap_ =new QPixmap(size);
        svgPixmap_->fill(Qt::transparent);
        QPainter painter(svgPixmap_);//绘图设备
        painter.setRenderHints(QPainter::Antialiasing);//抗锯齿
        renderer.render(&painter);
        bgColor=defaultColor;
    }
}


/*singleSelectGroup*/
/*************
public method 
*************/
SingleSelectGroup::SingleSelectGroup(QWidget *parent):QWidget(parent){}

SingleSelectGroup::SingleSelectGroup(QString prompt,QWidget *parent):prompt_(new QLabel(prompt)),QWidget(parent){
    layout=new QVBoxLayout(this);
    layout->setContentsMargins(0,0,0,0);
    layout->setSpacing(10);
    layout->setAlignment(Qt::AlignTop);
    layout->addWidget(prompt_);
}

void SingleSelectGroup::addItem(SingleSelectItem*singleSelect){
    singleSelectList_.push_back(singleSelect);
    layout->addWidget(singleSelect);
    connect(singleSelect,&SingleSelectItem::clicked,this,&SingleSelectGroup::onItemClicked);
}
/*************
private slots 
*************/
 void SingleSelectGroup::onItemClicked(){
 SingleSelectItem* clickedItem = qobject_cast<SingleSelectItem*>(sender());
    
    if (!clickedItem) return;
    // 如果点击的是当前已选中的项目，不做任何事
    if (clickedItem == currentSelected) return;
    
    // 取消之前选中的项目
    if (currentSelected) {
        currentSelected->setSelected(false);
    }
    
    // 设置新的选中项目
    clickedItem->setSelected(true);
    currentSelected = clickedItem;
 }