#include "navpanel.h"
#include "components/selectionmanager.h"
#include "components/selectitems.h"
#include <QVBoxLayout>

NavPanel::NavPanel(SelectionManager *manager, QWidget *parent)
    : QWidget(parent)
{
    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(6);
    layout->setAlignment(Qt::AlignTop);

    // 我喜欢
    auto *likeItem = new NavItem(":/icons/love.svg", "我喜欢", this);
    likeItem->setFixedHeight(50);
    manager->registerItem(likeItem);
    connect(likeItem, &NavItem::clicked, manager, [manager, likeItem]() {
        manager->selectItem(likeItem);
    });
    layout->addWidget(likeItem);

    // 本地
    auto *localItem = new NavItem(":/icons/load.svg", "本地和下载", this);
    localItem->setFixedHeight(50);
    manager->registerItem(localItem);
    connect(localItem, &NavItem::clicked, manager, [manager, localItem]() {
        manager->selectItem(localItem);
    });
    layout->addWidget(localItem);
}
