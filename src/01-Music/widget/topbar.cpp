#include "topbar.h"

TopBar::TopBar(QWidget *parent) : QWidget(parent)
{
    setupUI();
}

void TopBar::setupUI()
{
    setFixedHeight(45);

    // ============ 布局 ============
    mainLayout_ = new QHBoxLayout(this);
    mainLayout_->setContentsMargins(30, 10, 10, 0);
    mainLayout_->setSpacing(5);

    // ---- 左侧：导航按钮 ----
    backBtn_    = new MusicPlayWidget::StrokeHoverButton(":/icons/goback.svg",
                       QColor(31, 225, 100), this);
    forwardBtn_ = new MusicPlayWidget::StrokeHoverButton(":/icons/goahead.svg",
                       QColor(31, 225, 100), this);
    backBtn_->setToolTip("后退");
    forwardBtn_->setToolTip("前进");

    mainLayout_->addWidget(backBtn_);
    mainLayout_->addWidget(forwardBtn_);
    mainLayout_->addSpacing(19);

    // ---- 中间：搜索框 ----
    searchBox_ = new SearchBox(10, this);
    searchBox_->setMinimumWidth(150);
    searchBox_->setMaximumWidth(300);
    mainLayout_->addWidget(searchBox_, 1);

    mainLayout_->addSpacing(12);
    mainLayout_->addStretch();

    // ---- 右侧：窗口控制按钮 ----
    minimizeBtn_ = new MusicPlayWidget::StrokeHoverButton(":/icons/minimize.svg",
                       QColor(31, 225, 100), this);
    maximizeBtn_ = new MusicPlayWidget::StrokeHoverButton(":/icons/maxmize.svg",
                       QColor(31, 225, 100), this);
    closeBtn_    = new MusicPlayWidget::StrokeHoverButton(":/icons/close.svg",
                       QColor(31, 225, 100), this);
    minimizeBtn_->setToolTip("最小化");
    maximizeBtn_->setToolTip("最大化");
    closeBtn_->setToolTip("关闭");

    // 三个按钮统一高度
    const int controlBtnHeight = 15;
    minimizeBtn_->setFixedHeight(controlBtnHeight);
    maximizeBtn_->setFixedHeight(controlBtnHeight);
    closeBtn_->setFixedHeight(controlBtnHeight);

    mainLayout_->addWidget(minimizeBtn_, 0, Qt::AlignVCenter);
    mainLayout_->addWidget(maximizeBtn_, 0, Qt::AlignVCenter);
    mainLayout_->addWidget(closeBtn_,    0, Qt::AlignVCenter);

    // ============ 信号转发 ============
    connect(backBtn_,    &QPushButton::clicked, this, &TopBar::backClicked);
    connect(forwardBtn_, &QPushButton::clicked, this, &TopBar::forwardClicked);
    connect(minimizeBtn_, &QPushButton::clicked, this, &TopBar::minimizeClicked);
    connect(closeBtn_,   &QPushButton::clicked, this, &TopBar::closeClicked);

    // maximize：手动切换图标 → 转发信号
    connect(maximizeBtn_, &QPushButton::clicked, this, [this]() {
        maximized_ = !maximized_;
        maximizeBtn_->setIconPath(maximized_ ? ":/icons/collapse.svg"
                                             : ":/icons/maxmize.svg");
        emit maximizeClicked();
    });
}
