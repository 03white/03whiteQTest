#pragma once
#include <QPushButton>
#include <QPainter>
#include <QColor>

/*
    基类：只负责 hover/选中状态 + 圆角背景绘制
    子类自己决定内容长什么样（图标、文字等）

    三种状态：
    - 默认：透明背景
    - 悬浮：浅灰背景
    - 选中：绿色调背景
*/
class SelectableItem : public QPushButton
{
    Q_OBJECT
public:
    explicit SelectableItem(QWidget *parent = nullptr);

    void setSelected(bool selected);
    bool isSelected() const { return selected_; }

    // 可配置
    void setHoverColor(const QColor &color)   { hoverColor_ = color; }
    void setSelectedColor(const QColor &color) { selectedColor_ = color; }
    void setRadius(int r)                      { radius_ = r; }

protected:
    void paintEvent(QPaintEvent *event) override;
    void enterEvent(QEnterEvent *event) override;
    void leaveEvent(QEvent *event) override;

private:
    bool selected_ = false;
    int radius_ = 10;
    QColor bgColor_;
    QColor defaultColor_  {0, 0, 0, 0};
    QColor hoverColor_    {225, 225, 225};
    QColor selectedColor_ {"#D8D8D8"};
};
