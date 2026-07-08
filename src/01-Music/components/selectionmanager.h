#pragma once
#include <QObject>
#include <QVector>
#include "selectableitem.h"

/*
    通用单选管理器 — 管理一组 SelectableItem 的互斥选择

    用法：
        auto *manager = new SelectionManager(this);
        manager->registerItem(item1);
        manager->registerItem(item2);
        // item 的 clicked 信号连接到 manager 的槽
        connect(item1, &QPushButton::clicked, manager, [=]() { manager->selectItem(item1); });
*/
class SelectionManager : public QObject
{
    Q_OBJECT
public:
    explicit SelectionManager(QObject *parent = nullptr);

    void registerItem(SelectableItem *item);
    void selectItem(SelectableItem *item);
    void clearSelection();

    SelectableItem *currentItem() const { return currentSelected_; }
    bool hasSelection() const { return currentSelected_ != nullptr; }

signals:
    void selectionChanged(SelectableItem *current, SelectableItem *previous);

private:
    SelectableItem *currentSelected_ = nullptr;
    QVector<SelectableItem *> items_;
};
