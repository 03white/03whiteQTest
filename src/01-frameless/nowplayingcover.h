#pragma once
#include<QLabel>
#include<QPixmap>
#include<QPainter>
#include<QWidget>
#include<memory>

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
