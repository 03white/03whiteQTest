#pragma once
#include<QPushButton>
#include<QPixmap>
#include<QPainter>
#include<QColor>
#include<QSvgRenderer>
#include<QWidget>
#include<QLabel>
#include<QVBoxLayout>

/*
            ______________
1.图标+文字 |图标文字     |，无边框，透明背景
            --------------
3.悬停效果
4.点击效果
*/
class SingleSelectItem : public QPushButton
{
    Q_OBJECT
public:
    // constructor
    explicit SingleSelectItem(QWidget *parent = nullptr);
    SingleSelectItem(const QString &svgPath, const QString &text, QWidget *parent = nullptr);
    //setter
    void setSelected(bool selected);
protected:
    //event methods
    void paintEvent(QPaintEvent *event) override;
    void enterEvent(QEnterEvent *event) override;
    void leaveEvent(QEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
private:
    qint32 radius_;//圆角
    qreal widgetRatio;//宽高比
    bool selected_;
    QPixmap *svgPixmap_;
    QString svgPath_;
    QString text_;
    QColor bgColor;
    QColor defaultColor=QColor(0,0,0,0);
    QColor selectedColor=QColor("#ec4141");
    QColor hoverColor = QColor(225, 225, 225); 
    void init();
};



class SingleSelectGroup:public QWidget{
    Q_OBJECT
public:
    //constructor
    explicit SingleSelectGroup(QWidget *parent=nullptr);
    SingleSelectGroup(QString prompt,QWidget *parent=nullptr);
    //functional method
    void addItem(SingleSelectItem*singleSelect);
private slots:
    void onItemClicked();  // 处理项目点击
private:
    QLabel *prompt_;
    SingleSelectItem* currentSelected = nullptr;
    QVector<SingleSelectItem*>singleSelectList_;
    QVBoxLayout *layout;

};