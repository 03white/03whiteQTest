#include "hoverrowitemdelegate.h"
#include <QPainter>

HoveredRowItemDelegate::HoveredRowItemDelegate(QTableWidget *parent)
    : QStyledItemDelegate{parent}
{
    tableWidget = parent;
}

void HoveredRowItemDelegate::setHoveredRow(int row)
{
    hoveredRow = row;
}

void HoveredRowItemDelegate::setHoverCssColor(const QString &cssColor)
{
    QColor color(cssColor);
    if (color.isValid()) hoverColor = color;
}

void HoveredRowItemDelegate::setSelectedCssColor(const QString &cssColor)
{
    QColor color(cssColor);
    if (color.isValid()) selectedColor = color;
}

void HoveredRowItemDelegate::paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    if (!tableWidget)
    {
        QStyledItemDelegate::paint(painter, option, index);
        return;
    }

    bool rowUnderMouse = (index.row() == hoveredRow);
    bool selected = option.state.testFlag(QStyle::State_Selected);
    bool isIconColumn = (index.column() >= 1 && index.column() <= 4);
    
    // 显示图标的条件：鼠标悬停 或 该行被选中
    bool shouldShowIcon = (rowUnderMouse || selected);
    
    // 背景色渲染
    if (rowUnderMouse || selected) {
        QColor brushColor = selected ? selectedColor : hoverColor;
        painter->fillRect(option.rect, brushColor);
    }
    
    // 图标列：只在满足条件时显示
    if (isIconColumn && !shouldShowIcon) {
        return;
    }
    
    // 取消系统默认样式
    QStyleOptionViewItem fixedOption = option;
    fixedOption.state &= ~(QStyle::State_MouseOver | QStyle::State_Selected | QStyle::State_HasFocus);
    fixedOption.backgroundBrush = Qt::NoBrush;
    fixedOption.palette.setColor(QPalette::Highlight, Qt::transparent);
    fixedOption.palette.setColor(QPalette::HighlightedText, option.palette.color(QPalette::Text));
    
    // 绘制文本
    QStyledItemDelegate::paint(painter, fixedOption, index);
}