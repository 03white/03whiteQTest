#include "selectableitem.h"

SelectableItem::SelectableItem(QWidget *parent)
    : QPushButton(parent)
    , bgColor_(defaultColor_)
{
}

void SelectableItem::setSelected(bool selected)
{
    selected_ = selected;
    if (selected_)
        bgColor_ = selectedColor_;
    else
        bgColor_ = defaultColor_;
    update();
}

void SelectableItem::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    QPainter bgPainter(this);
    bgPainter.setRenderHint(QPainter::Antialiasing);
    bgPainter.setPen(Qt::NoPen);
    bgPainter.setBrush(bgColor_);
    bgPainter.drawRoundedRect(rect(), radius_, radius_);
}

void SelectableItem::enterEvent(QEnterEvent *event)
{
    Q_UNUSED(event);
    if (!selected_) {
        bgColor_ = hoverColor_;
        update();
    }
}

void SelectableItem::leaveEvent(QEvent *event)
{
    Q_UNUSED(event);
    if (!selected_) {
        bgColor_ = defaultColor_;
        update();
    }
}
