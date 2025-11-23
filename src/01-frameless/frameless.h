#pragma once
#include "components/iconbutton.h"
#include "components/singleSelect.h"
#include "components/musicplaywidget.h"
#include "components/strokehoverbutton.h"
#include <QApplication>
#include <QWidget>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QMouseEvent>
#include <QPainter>
#include <QMouseEvent>
class FramelessWindow : public QWidget
{
    Q_OBJECT

public:
    FramelessWindow(QWidget *parent = nullptr) : QWidget(parent)
    {
        // 设置无边框和透明背景
        setWindowFlags(Qt::FramelessWindowHint);
        resize(1024, 650);
        setMinimumSize(400, 300);
        initUI();
    }
    void initUI()
    {

        mainLayout = new QHBoxLayout(this); // 设置主UI布局为水平
        mainLayout->setContentsMargins(0, 0, 0, 0);
        leftPage = new QWidget;
        rightPage = new QWidget;
        // leftPage->setStyleSheet("background-color: white;");   // 左边背景为白色
        rightPage->setStyleSheet("background-color: green;"); // 右边背景为绿色
        mainLayout->addWidget(leftPage, 1);
        mainLayout->addWidget(rightPage, 4);

        subVLayout = new QVBoxLayout(rightPage);
        subVLayout->setContentsMargins(0, 15, 0, 0);
        subVLayout->setSpacing(0);
        rTopBar = new QWidget;
        rMidmainWidget = new QWidget;
        rbBar = new QWidget;
        rTopBar->setStyleSheet("background-color:white");
        rTopBar->setFixedHeight(30); // 让标题栏高度固定
        rMidmainWidget->setStyleSheet("background-color:yellow");
        rbBar->setStyleSheet("background-color:white");
        subVLayout->addWidget(rTopBar, 1);
        subVLayout->addWidget(rMidmainWidget, 8);
        subVLayout->addWidget(rbBar, 1);

        minBtn = new customIcon(":/icons/minimize.svg", "Minimize", 5, this);
        maxBtn = new customIcon(":/icons/maxmize.svg", "Maxmize", 5, this);
        closeBtn = new customIcon(":/icons/close.svg", "Close", 5, this);
        minBtn->setFixedSize(20, 20);
        maxBtn->setFixedSize(20, 20);
        closeBtn->setFixedSize(20, 20);
        topBarLayout = new QHBoxLayout(rTopBar);
        topBarLayout->setContentsMargins(0, 0, 10, 0);
        topBarLayout->setSpacing(25);
        topBarLayout->setAlignment(Qt::AlignCenter); // 垂直居中
        topBarLayout->addStretch();
        topBarLayout->addWidget(minBtn);
        topBarLayout->addWidget(maxBtn);
        topBarLayout->addWidget(closeBtn);

        playAndPauseBtn = new IconButton(":icons/playing.svg", ":icons/pause.svg", "PlayAndPause", 10, this);
        preBtn = new customIcon(":icons/pre.svg", "Pre", 10, this);
        nextBtn = new customIcon(":icons/next.svg", "Next", 10, this);
        playModel = new customIcon(":icons/randomplay.svg", "Random", 10, this);
        soundBtnTest = new StrokeHoverButton(":icons/sound.svg",QColor(0,255,0),this);
        playingCover = new MusicPlayWidget::NowPlayingCover(":pics/donadona.png", ":pics/coverhover.svg", this);
        scrollText =new MusicPlayWidget::ScrollTextWidget("123456789",this);
        playAndPauseBtn->setFixedSize(30, 30);
        preBtn->setFixedSize(30, 30);
        nextBtn->setFixedSize(30, 30);
        playModel->setFixedSize(30, 30);
        soundBtnTest->setFixedSize(25, 25);
        scrollText->setFixedSize(40,10);
        bottomBarMidLayout = new QHBoxLayout(rbBar);
        bottomBarMidLayout->setSpacing(15);
        bottomBarMidLayout->addWidget(playingCover, 0, Qt::AlignLeft);
        bottomBarMidLayout->addWidget(scrollText);
        bottomBarMidLayout->addStretch(1);
        bottomBarMidLayout->addWidget(playModel);
        bottomBarMidLayout->addWidget(preBtn);
        bottomBarMidLayout->addWidget(playAndPauseBtn);
        bottomBarMidLayout->addWidget(nextBtn);
        bottomBarMidLayout->addWidget(soundBtnTest);
        bottomBarMidLayout->addStretch(1);

        loveBtn = new SingleSelectItem(":icons/love.svg", "我喜欢", this);
        loadBtn = new SingleSelectItem(":icons/load.svg", "本地和下载", this);
        loveBtn->setFixedHeight(32);
        loadBtn->setFixedHeight(32);
        leftPageLayout = new QVBoxLayout(leftPage);
        leftPageLayout->setContentsMargins(20, 75, 20, 200);
        singleSelectGroup = new SingleSelectGroup("我的音乐");
        singleSelectGroup->addItem(loveBtn);
        singleSelectGroup->addItem(loadBtn);
        leftPageLayout->addWidget(singleSelectGroup);

        // 信号槽连接
        connect(minBtn, &QPushButton::clicked, this, &QWidget::showMinimized);
        connect(maxBtn, &QPushButton::clicked, [this]()
                { isMaximized() ? showNormal() : showMaximized(); });
        connect(closeBtn, &QPushButton::clicked, this, &QWidget::close);
    }

protected:
    void mousePressEvent(QMouseEvent *event) override
    {
        if (event->button() == Qt::LeftButton)
        {
            dragPos = event->globalPos() - frameGeometry().topLeft();
            dragging = true;
        }
    }
    void mouseMoveEvent(QMouseEvent *event) override
    {
        if (dragging && (event->buttons() & Qt::LeftButton))
        {
            move(event->globalPos() - dragPos);
        }
    }
    void mouseReleaseEvent(QMouseEvent *event) override
    {
        dragging = false;
    }

private:
    QHBoxLayout *mainLayout;
    QVBoxLayout *subVLayout;
    QWidget *leftPage;
    QWidget *rightPage;
    QWidget *rTopBar;
    QWidget *rMidmainWidget;
    QWidget *rbBar;
    QHBoxLayout *topBarLayout;
    customIcon *minBtn;
    customIcon *maxBtn;
    customIcon *closeBtn;
    QHBoxLayout *bottomBarMidLayout;
    QHBoxLayout *bottomBarLeftLayout;
    QHBoxLayout *bottomBarRightLayout;
    IconButton *playAndPauseBtn;
    customIcon *preBtn;
    customIcon *nextBtn;
    customIcon *playModel;
    customIcon *soundBtn;
    StrokeHoverButton *soundBtnTest;
    QVBoxLayout *leftPageLayout;
    SingleSelectGroup *singleSelectGroup;
    SingleSelectItem *loveBtn;
    SingleSelectItem *loadBtn;
    MusicPlayWidget::NowPlayingCover *playingCover;
    MusicPlayWidget::ScrollTextWidget *scrollText;
    QPoint dragPos;
    bool dragging = false;
};
