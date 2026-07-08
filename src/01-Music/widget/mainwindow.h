#pragma once
#include "utils/framelesswindow.h"
#include <QStackedWidget>
#include <QHash>

class TopBar;
class SelectionManager;
class SelectableItem;
class UserPanel;
class NavPanel;
class PlaylistPanel;

class MainWindow : public FramelessWindow
{
    Q_OBJECT
public:
    MainWindow(QWidget *parent = nullptr);

private:
    void setupUI();
    void setupContentPages();

    SelectionManager *selectionManager_;
    TopBar *topBar_;
    UserPanel *userPanel_;
    NavPanel *navPanel_;
    PlaylistPanel *playlistPanel_;
    QStackedWidget *contentStack_;                  // 中间内容区（多页面切换）
    QHash<SelectableItem*, int> itemPageMap_;       // item → page index
    QWidget *bottomPlayer_;
};
