#include "playlistpanel.h"
#include "components/selectionmanager.h"
#include "components/selectitems.h"
#include <QVBoxLayout>

PlaylistPanel::PlaylistPanel(SelectionManager *manager, QWidget *parent)
    : QWidget(parent)
{
    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(6);
    layout->setAlignment(Qt::AlignTop);

    // ---- 自建歌单 ----
    auto *myHeader = new PlaylistHeader("自建歌单", this);
    layout->addWidget(myHeader);

    // TODO: 后续从数据加载歌单列表
    auto *item1 = new PlaylistItem("我的歌单 1", 5, this);
    item1->setFixedHeight(50);
    manager->registerItem(item1);
    connect(item1, &PlaylistItem::clicked, manager, [manager, item1]() {
        manager->selectItem(item1);
    });
    layout->addWidget(item1);

    // ---- 收藏歌单 ----
    auto *favHeader = new PlaylistHeader("收藏歌单", this);
    layout->addWidget(favHeader);

    auto *favItem1 = new PlaylistItem("喜欢的音乐", 5, this);
    favItem1->setFixedHeight(50);
    manager->registerItem(favItem1);
    connect(favItem1, &PlaylistItem::clicked, manager, [manager, favItem1]() {
        manager->selectItem(favItem1);
    });
    layout->addWidget(favItem1);
}
