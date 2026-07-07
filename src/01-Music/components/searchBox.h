#pragma once
#include"strokehoverbutton.h"
#include<QWidget>
#include<QPainter>
#include<QHBoxLayout>

class SearchBox:public QWidget{
    Q_OBJECT
public:
    explicit SearchBox(qint32 radius=10,QWidget *parent=nullptr);
protected:
    void paintEvent(QPaintEvent *event)override;
    void enterEvent(QEnterEvent *event)override;
    void leaveEvent(QEvent *event)override;
private:
    bool hovered_;
    QFont font_;
    qint32 radius_;
    const QString tips_="搜索音乐";
    MusicPlayWidget::StrokeHoverButton *searchbtn_;
    QHBoxLayout *layout_;
};






















