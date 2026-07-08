#include "mainWindow.h"
#include "topbar.h"
#include "userpanel.h"
#include "navpanel.h"
#include "playlistpanel.h"
#include "songlistpage.h"
#include "components/selectionmanager.h"

#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QLabel>
#include <QWidget>

MainWindow::MainWindow(QWidget *parent)
    : FramelessWindow(parent)
{
    setBackgroundColor(QColor("#F0F0F0"));
    setupUI();
}

void MainWindow::setupUI()
{
    // ============ 中央选择管线（NavPanel 和 PlaylistPanel 共享）============
    selectionManager_ = new SelectionManager(this);

    // ============ 根布局：左右分区 ============
    QHBoxLayout *rootLayout = new QHBoxLayout(this);
    rootLayout->setContentsMargins(10, 10, 10, 10);
    rootLayout->setSpacing(0);

    // ======== 左侧栏：User + Nav + Playlist ========
    QWidget *leftPanel = new QWidget(this);
    leftPanel->setObjectName("leftPanel");
    leftPanel->setMinimumWidth(200);
    leftPanel->setMaximumWidth(300);
    leftPanel->setStyleSheet("background: #F0F0F0; border-radius: 8px;");

    QVBoxLayout *leftLayout = new QVBoxLayout(leftPanel);
    leftLayout->setContentsMargins(20, 10, 30, 10);
    leftLayout->setSpacing(0);

    userPanel_ = new UserPanel(leftPanel);
    leftLayout->addWidget(userPanel_);

    navPanel_ = new NavPanel(selectionManager_, leftPanel);
    leftLayout->addWidget(navPanel_);

    playlistPanel_ = new PlaylistPanel(selectionManager_, leftPanel);
    leftLayout->addWidget(playlistPanel_, 1);

    rootLayout->addWidget(leftPanel, 1);

    // ======== 右侧区域：3/4 ========
    QWidget *rightArea = new QWidget(this);
    QVBoxLayout *rightLayout = new QVBoxLayout(rightArea);
    rightLayout->setContentsMargins(10, 10, 10, 10);
    rightLayout->setSpacing(10);

    // ---- 上部白块：TopBar + 内容区 ----
    QWidget *upperBlock = new QWidget(rightArea);
    upperBlock->setStyleSheet("background: #F6F6F6; border-radius: 8px;");
    QVBoxLayout *upperLayout = new QVBoxLayout(upperBlock);
    upperLayout->setContentsMargins(0, 0, 0, 0);
    upperLayout->setSpacing(0);

    topBar_ = new TopBar(upperBlock);
    upperLayout->addWidget(topBar_);

    // ---- 内容区：QStackedWidget 页面切换 ----
    contentStack_ = new QStackedWidget(upperBlock);
    contentStack_->setObjectName("contentStack");

    // 默认页面（未选中任何导航项时显示）
    auto *defaultPage = new QWidget(contentStack_);
    auto *defaultLayout = new QVBoxLayout(defaultPage);
    auto *defaultLabel = new QLabel("Welcome / 默认页面", defaultPage);
    defaultLabel->setAlignment(Qt::AlignCenter);
    defaultLabel->setStyleSheet("font-size: 20px; color: #999;");
    defaultLayout->addWidget(defaultLabel);
    contentStack_->addWidget(defaultPage);  // index 0

    upperLayout->addWidget(contentStack_, 1);

    rightLayout->addWidget(upperBlock, 1);

    // ---- 下部白块：播放栏 ----
    bottomPlayer_ = new QWidget(rightArea);
    bottomPlayer_->setObjectName("bottomPlayer");
    bottomPlayer_->setFixedHeight(80);
    bottomPlayer_->setStyleSheet("background: #F6F6F6; border-radius: 8px;");
    rightLayout->addWidget(bottomPlayer_);

    rootLayout->addWidget(rightArea, 3);

    // ============ 连接 TopBar 信号 ============
    connect(topBar_, &TopBar::minimizeClicked, this, &QWidget::showMinimized);
    connect(topBar_, &TopBar::maximizeClicked, this, [this]() {
        if (isMaximized()) showNormal(); else showMaximized();
    });
    connect(topBar_, &TopBar::closeClicked, this, &QWidget::close);

    // ============ 导航切换 → 页面切换 ============
    connect(selectionManager_, &SelectionManager::selectionChanged,
            this, [this](SelectableItem *current, SelectableItem *previous) {
        Q_UNUSED(previous);
        if (!current) {
            contentStack_->setCurrentIndex(0);
            return;
        }
        if (itemPageMap_.contains(current)) {
            contentStack_->setCurrentIndex(itemPageMap_.value(current));
        } else {
            contentStack_->setCurrentIndex(0);
        }
    });

    // ============ 为所有导航项创建对应页面 ============
    setupContentPages();
}

void MainWindow::setupContentPages()
{
    QList<SelectableItem*> items = navPanel_->findChildren<SelectableItem*>()
                                 + playlistPanel_->findChildren<SelectableItem*>();

    for (auto *item : items) {
        if (itemPageMap_.contains(item)) continue;

        auto *page = new SongListPage(item->text(), contentStack_);
        int idx = contentStack_->addWidget(page);
        itemPageMap_.insert(item, idx);
    }

    

    contentStack_->setCurrentIndex(0);
}
