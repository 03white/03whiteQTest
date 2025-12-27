#pragma once
#include<QPushButton>
#include<QPainter>
#include<QPixmap>
#include<QVBoxLayout>
#include<QSvgRenderer>
#include<memory>
/*
    提示头+一些single item选择
1.提示头是： | 灰色文字   +   /\  |
2.提示头的灰色文字和/\有颜色变深的hover效果
3.提示头的文字和/\被点击后，会下沉，释放鼠标后，会弹起恢复
4.提示头的文字和/\被点击后，会像TreeWidget一样展开item子项供我们选择
*/
namespace SongMenu{
class SongMenuSingleSelectItem : public QPushButton{
public:
    //constructor
    SongMenuSingleSelectItem(QString text="",qint32 radius=0,QWidget *parent=nullptr);
    //setter
    void setSelected(bool selected);
protected:
    //event method
    void paintEvent(QPaintEvent *event)override;
    void enterEvent(QEnterEvent *event) override;
    void leaveEvent(QEvent *event) override;
private:
    bool selected_;
    qint32 radius_;//圆角
    QString text_; //歌单名字
    QColor bgColor_;
    QColor defaultColor_=QColor(0,0,0,0);
    QColor selectedColor_=QColor("#31c27c");
    QColor hoverColor_ = QColor(225, 225, 225); 
};

class TextButton:public QPushButton{
public:
    TextButton(QString text="",QWidget *parent=nullptr);
protected:
    void paintEvent(QPaintEvent *event)override;
    void enterEvent(QEnterEvent *event)override;
    void leaveEvent(QEvent *event)override;
    //void mousePressEvent(QMouseEvent *event)override;
    //void mouseReleaseEvent(QMouseEvent *event)override;
private:
    QString text_;
    QFont font_;
    QColor textColor_;
    QColor hoveredColor_;
    QColor defaultColor_;
};

class IconButton:public QPushButton{
public:
    IconButton(QString svgPath="",QWidget *parent=nullptr);
protected:
    void paintEvent(QPaintEvent *event)override;
    void enterEvent(QEnterEvent *event)override;
    void leaveEvent(QEvent *event)override;
private:
    std::unique_ptr<QPixmap>iconPixmap_;
    qreal widgetRatio_; 
    QColor iconColor_;
    QColor hoveredColor_;
    QColor defaultColor_;
};

class SongMenuSingleSelectHeader:public QWidget{
public:
    SongMenuSingleSelectHeader(QString prompt="",QString svgPathCreate="",QString svgPathDisplay="",QString svgPathRetract="");
protected:
   // void paintEvent(QPaintEvent *event)override;
private:
    QString prompt_;
    QPixmap createNewSongMenuPixmap_;
    QPixmap displaySongMenuPixmap_;
    QPixmap retractSongMenuPixmap_;
};

class SongMenuSingleSelectGroup:public QWidget{
public:

private:
    QString text_;//创建歌单提示文字
    SongMenuSingleSelectItem *currentSelectedItem_;
    QVector<SongMenuSingleSelectItem*> songMenuSingleSelectList_;
    QVBoxLayout *layout_;
};
}
