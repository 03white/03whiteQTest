#pragma once
#include <QPushButton>
#include <QString>
#include <QtSvg>
#include <QPixmap>
#include <QImage>
#include <QPainter>
/*
1.有图标：svg(矢量)图标
2.形状：矩形（近似正方形），贴合图标
3.静态色彩：透明,无边框
4.悬停效果：悬停时，图标有绿色描边
5.受击反馈：无     
*/
namespace MusicPlayWidget{

class StrokeHoverButton:public QPushButton{
    Q_OBJECT
public:
    //constructor
    StrokeHoverButton(QString iconPath="",QColor hoverColor=QColor(31,225,100,1),QWidget *parent=nullptr);
    // 更换图标（最大化/还原切换用）
    void setIconPath(const QString &path);
protected:
    void paintEvent(QPaintEvent *event)override;
    void enterEvent(QEnterEvent *event)override;
    void leaveEvent(QEvent *event)override;
private:
    QSvgRenderer *svgRenderer_ = nullptr;  // 矢量渲染器，每次 paint 按实际尺寸渲染
    qreal widgetRatio_;                    // 图标的宽高比
    QColor hoverColor_;
    bool isHovered_;
};

}
