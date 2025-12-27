#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>
#include <QPainter>
#include <QKeyEvent>
#include <QTimer>
#include<QQueue>
#include<QRandomGenerator>

enum Direct{
    UP,
    LEFT,
    DOWN,
    RIGHT
};

struct ChangePoint{
    ChangePoint(QPoint pos,Direct dir,qint32 count):pos_(pos),dir_(dir),count_(count){}
    QPoint pos_;
    Direct dir_;
    qint32 count_;//完成转折的SnakeNode数量
};

class SnakeNode{
public:
    SnakeNode(QPoint pos,qint32 width,qint32 height,Direct dir=RIGHT):pos_(pos),width_(width),height_(height),dir_(dir){
    }
public:
    QPoint pos(){
        return pos_;
    }
    qint32 width(){
        return width_;
    }
    qint32 height(){
        return height_;
    }
    Direct dir(){
        return dir_;
    }
    void setPos(const QPoint pos){
        pos_=pos;
    }
    void setWidth(const qint32 width){
        width_=width;
    }
    void setHeight(const qint32 height){
        height_=height;
    }
    void setDir(const Direct dir){
        dir_=dir;
    }
private:
    QPoint pos_;
    qint32 width_;
    qint32 height_;
    Direct dir_;
};

class Food{
public:
    QPoint pos(){
        return pos_;
    }
    qint32 width(){
        return width_;
    }
    qint32 height(){
        return height_;
    }
    void setPos(const QPoint pos){
        pos_=pos;
    }
    void setWidth(const qint32 width){
        width_=width;
    }
    void setHeight(const qint32 height){
        height_=height;
    }
private:
    QPoint pos_;
    qint32 width_;
    qint32 height_;
};

class MainWindow : public QWidget
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
protected:
    void paintEvent(QPaintEvent*ev){
        QPainter painter(this);
        QPen penSnake(QColor(qRgb(0,255,0)));
        QBrush brushSnake(QColor(qRgb(0,255,0)),Qt::SolidPattern);
        painter.setPen(penSnake);
        painter.setBrush(brushSnake);
        for(auto it=snakeBody.begin();it!=snakeBody.end();it++){
            painter.drawRect(it->pos().x(),it->pos().y(),it->width(),it->height());
        }
        QPen penFood(QColor(qRgb(255,0,0)));
        QBrush brushFood(QColor(qRgb(255,0,0)),Qt::SolidPattern);
        painter.setPen(penFood);
        painter.setBrush(brushFood);
        painter.drawRect(food.pos().x(),food.pos().y(),food.width(),food.height());
    }
    void keyPressEvent(QKeyEvent*ev){

        changePos_=snakeBody.back().pos();
        if(ev->key()==Qt::Key_W){
            changeDir_=UP;
        }else if(ev->key()==Qt::Key_S){
            changeDir_=DOWN;
        }else if(ev->key()==Qt::Key_A){
            changeDir_=LEFT;
        }else{
            changeDir_=RIGHT;
        }
        changePointList.emplace_back(changePos_,changeDir_,0);
    }
    void keyReleaseEvent(QKeyEvent*ev){
    }
private:
    QTimer*timer_;
    QPoint changePos_;//转折点
    Direct changeDir_;//转折方向
    QVector<SnakeNode>snakeBody;
    QVector<ChangePoint>changePointList;
    Food food;
    bool crackCheck();//碰撞检测
public slots:
};
#endif // WIDGET_H
