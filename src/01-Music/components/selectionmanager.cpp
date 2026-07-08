#include "selectionmanager.h"

SelectionManager::SelectionManager(QObject *parent)
    : QObject(parent)
{
}

void SelectionManager::registerItem(SelectableItem *item)
{
    if (!item || items_.contains(item)) return;
    items_.push_back(item);
}

void SelectionManager::selectItem(SelectableItem *item)
{
    if (!item || item == currentSelected_) return;

    SelectableItem *previous = currentSelected_;

    if (currentSelected_) {
        currentSelected_->setSelected(false);
    }

    item->setSelected(true);
    currentSelected_ = item;

    emit selectionChanged(item, previous);
}

void SelectionManager::clearSelection()
{
    if (currentSelected_) {
        SelectableItem *previous = currentSelected_;
        currentSelected_->setSelected(false);
        currentSelected_ = nullptr;
        emit selectionChanged(nullptr, previous);
    }
}
