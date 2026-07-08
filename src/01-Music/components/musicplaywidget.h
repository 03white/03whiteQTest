#pragma once
#include<QLabel>
#include<QSvgRenderer>
#include<QPushButton>
#include<QPixmap>
#include<QPainter>
#include<QWidget>
#include<QTimer>
#include<QHBoxLayout>
#include<QVBoxLayout>
#include<memory>
#include "strokehoverbutton.h"
namespace MusicPlayWidget{

class NowPlayingCover:public QLabel{
public:
    //constructor
    NowPlayingCover(const QString &songPath,const QString &hoverPath,QWidget *parent=nullptr);
    //setter
    void setSongPixmap(const QString &songPath);
protected:
    void paintEvent(QPaintEvent*event)override;
    void enterEvent(QEnterEvent*event)override;
    void leaveEvent(QEvent*event)override;
private:
    bool hovered_;
    QString songPath_;
    std::unique_ptr<QPixmap>songPixmap_;
    std::unique_ptr<QPixmap>hoverPixmap_;
};

class PlayIconButton:public QPushButton{
    Q_OBJECT
public:
    //constructor
    PlayIconButton(const QString &iconPath,const QString &iconHint="",QWidget *parent=nullptr);
protected:
    void paintEvent(QPaintEvent *event)override;
    void enterEvent(QEnterEvent *event)override;
    void leaveEvent(QEvent *event)override;
private:
    bool hovered_;
    qreal iconHWRatio_;
    QString iconHint_;
    std::unique_ptr<QPixmap>lovePixmap_;
};

class ScrollTextWidget:public QWidget{
    Q_OBJECT
public:
    //constructor
    ScrollTextWidget(const QString &text="",QWidget *parent=nullptr);
    //setter
    void setText(const QString &text);
    void setScrollSpeed(int speed); // 像素/秒
protected:
    void paintEvent(QPaintEvent *event)override;
private:
    enum class ScrollState{//类型安全的枚举
        LeftToRight,       //从左向右滚动
        RightToLeft,       //从右向左滚动
        Pause,             //暂停
        Init
    };
    QString text_;
    qint32 scrollPos_;
    qint32 scrollSpeed_;
    ScrollState state_;
    QTimer *timer_;
    void updateScrollState();
    void updateScroll();
};

class MusicPlayWidget:public QWidget{
    Q_OBJECT
public:
    MusicPlayWidget(NowPlayingCover*npc,ScrollTextWidget*stw,QWidget*parent=nullptr);
    void addItem(StrokeHoverButton *btn);
private:
    QHBoxLayout *mainLayout_;
    QVBoxLayout *rightLayout_;
    QHBoxLayout *rbLayout_;
    StrokeHoverButton *lovedBtn;
    StrokeHoverButton *loadSongBtn;
};






}
