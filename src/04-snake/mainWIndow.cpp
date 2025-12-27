#include "mainWindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QWidget(parent)
{
    for(int i=0;i<30;i++){
        SnakeNode snakeNode(QPoint(100+i*10,100),20,20);
        snakeBody.push_back(snakeNode);
    }
    qint32 foodX=QRandomGenerator::global()->bounded(this->width()-20);
    qint32 foodY=QRandomGenerator::global()->bounded(this->height()-20);
    food.setPos(QPoint(foodX,foodY));
    food.setWidth(20);
    food.setHeight(20);
    this->timer_=new QTimer(this);
    timer_->start(20);
    connect(timer_,&QTimer::timeout,this,[=](){
        //如果碰到食物，就增加snakeBody长度，并更新新的事物坐标




        for(auto it=snakeBody.rbegin();it!=snakeBody.rend();it++){
            for(auto c=changePointList.begin();c!=changePointList.end();c++){
                if(it->pos()==c->pos_){
                    it->setDir(c->dir_);
                    c->count_++;
                    if(c->count_==snakeBody.size()){
                        changePointList.erase(c);
                    }
                    break;
                }
            }
            QPoint pos=it->pos();
            if(it->dir()==LEFT){
                pos.rx()-=2;
            }else if(it->dir()==RIGHT){
                pos.rx()+=2;
            }else if(it->dir()==UP){
                pos.ry()-=2;
            }else{
                pos.ry()+=2;
            }
            it->setPos(pos);
        }
        if(snakeBody.first().pos().y()<=0&&snakeBody.first().dir()==UP){
            int i=0;
            for(auto it=snakeBody.rbegin();it!=snakeBody.rend();it++){
                QPoint pos(it->pos().x(),this->height()+i*10);
                it->setPos(pos);
                i++;
            }
        }
        if(snakeBody.first().pos().y()>=this->height()&&snakeBody.first().dir()==DOWN){
            int i=0;
            for(auto it=snakeBody.rbegin();it!=snakeBody.rend();it++){
                QPoint pos(it->pos().x(),0-i*10);
                it->setPos(pos);
                i++;
            }
        }
        if(snakeBody.first().pos().x()>=this->width()&&snakeBody.first().dir()==RIGHT){
            int i=0;
            for(auto it=snakeBody.rbegin();it!=snakeBody.rend();it++){
                QPoint pos(0-i*10,it->pos().y());
                it->setPos(pos);
                i++;
            }

        }
        if(snakeBody.first().pos().x()<=0&&snakeBody.first().dir()==LEFT){
            int i=0;
            for(auto it=snakeBody.rbegin();it!=snakeBody.rend();it++){
                QPoint pos(this->width()+i*10,it->pos().y());
                it->setPos(pos);
                i++;
            }

        }
        this->update();
    });
}
MainWindow::~MainWindow() {}

bool MainWindow::crackCheck()
{
}
