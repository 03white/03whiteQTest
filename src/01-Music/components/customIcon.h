#pragma once
#include <QPushButton>
#include <QString>
#include <QtSvg>
#include <QPixmap>
#include <QPainter>
#include <QPaintEvent>
#include <QMouseEvent>
#include <QResizeEvent>
#include <QFocusEvent>
/*
1.有图标：svg(矢量)图标
2.形状：矩形（近似正方形），可设置圆角
3.静态色彩：透明,无边框
4.悬停效果：悬停时，按钮由透明转浅灰色
5.点击/按下的受击反馈，图标在鼠标按下时缩小，在鼠标弹起时大小复原     
*/
class customIcon : public QPushButton{
    Q_OBJECT
    Q_PROPERTY(qreal rotationAngle READ rotationAngle WRITE setRotationAngle NOTIFY rotationAngleChanged)
public:
    //constructor
    customIcon(QString iconPath, QString hint = "", int r = 0, QWidget *parent = nullptr);
    customIcon(const QPixmap &icon, QString hint = "", int r = 0, QWidget *parent = nullptr);
    //setter
    void setRotationAngle(qreal angle = 0){rotation = angle;update();}
protected:
    QPixmap *iconImg = nullptr;               // 位图模式（向后兼容）
    QSvgRenderer *svgRenderer_ = nullptr;     // SVG 模式：直接矢量渲染，无锯齿
    void paintEvent(QPaintEvent* event);
    void enterEvent(QEnterEvent *event);
    void leaveEvent(QEvent* event);
    void mousePressEvent(QMouseEvent* event);
    void mouseReleaseEvent(QMouseEvent* event);
    //getter
    qreal rotationAngle() const {return rotation;}
signals:
    void rotationAngleChanged();
private:
    int radius;
    qreal widgetRatio; //图标的宽高比，用来保证图标不发生形变
    qreal iconSizeRate = 0.8;//受击的图标放缩比率
    qreal rotation = 0;    
    QString iconHint;
    /* for hover and click effects */
    QColor bgColor;
    QColor defaultColor = QColor(0, 0, 0, 0);
    QColor hoverColor = QColor(241, 241, 241, 200);
};
