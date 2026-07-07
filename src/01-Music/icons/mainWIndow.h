#pragma once
#include "components/iconbutton.h"
#include "components/singleSelect.h"
#include "components/musicplaywidget.h"
#include "components/strokehoverbutton.h"
#include "components/songMenuSingleSelect.h"
#include "components/searchBox.h"
#include "widget/localAndLoadWidget/delegate/hoverrowitemdelegate.h"
#include <QApplication>
#include <QWidget>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QMouseEvent>
#include <QPainter>
#include <QMouseEvent>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QHeaderView>

class MainWindow : public QWidget
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr) : QWidget(parent)
    {
        // 设置无边框和透明背景
        setWindowFlags(Qt::FramelessWindowHint);
        resize(1039, 685);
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
       // rightPage->setStyleSheet("background-color: white;"); // 右边背景为绿色
        mainLayout->addWidget(leftPage, 1);
        mainLayout->addWidget(rightPage, 4);

        subVLayout = new QVBoxLayout(rightPage);
        subVLayout->setContentsMargins(0, 10, 10, 10);
        subVLayout->setSpacing(10);
        rTopBar = new QWidget;
        rMidmainWidget = new QWidget;
        rTopMidContainWidget=new QWidget;
        rbBar = new QWidget;
        //rTopBar->setStyleSheet("background-color:green;border-radius: 10px;");
        //rTopBar->setFixedHeight(30); // 让标题栏高度固定
        //rMidmainWidget->setStyleSheet("background-color:yellow;border-radius: 10px;");
        rTopMidContainWidget->setStyleSheet("background-color:white;border-radius: 10px;");
        rbBar->setStyleSheet("background-color:white;border-radius: 10px;");
        rTopMidContainLayout=new QVBoxLayout(rTopMidContainWidget);
        rTopMidContainLayout->setContentsMargins(0,0,0,0);
        rTopMidContainLayout->setSpacing(10);
        rTopMidContainLayout->addWidget(rTopBar,1);
        rTopMidContainLayout->addWidget(rMidmainWidget,9);
        subVLayout->addWidget(rTopMidContainWidget, 9.2);
        subVLayout->addWidget(rbBar, 0.8);

        minBtn = new customIcon(":/icons/minimize.svg", "Minimize", 5, this);
        maxBtn = new customIcon(":/icons/maxmize.svg", "Maxmize", 5, this);
        closeBtn = new customIcon(":/icons/close.svg", "Close", 5, this);
        goBack=new MusicPlayWidget::StrokeHoverButton(":/icons/goback.svg",QColor(Qt::black),this);
        goAhead=new MusicPlayWidget::StrokeHoverButton(":/icons/goahead.svg",QColor(Qt::black),this);
        searchBox=new SearchBox(10,this);
        minBtn->setFixedSize(20, 20);
        maxBtn->setFixedSize(20, 20);
        closeBtn->setFixedSize(20, 20);
        goBack->setFixedSize(25,25);
        goAhead->setFixedSize(25,25);
        searchBox->setFixedSize(200,30);
        topBarLayout = new QHBoxLayout(rTopBar);
        topBarLayout->setContentsMargins(20, 0, 10, 0);
        topBarLayout->setSpacing(25);
        topBarLayout->setAlignment(Qt::AlignCenter); // 垂直居中
        topBarLayout->addWidget(goBack);
        topBarLayout->addWidget(goAhead);
        topBarLayout->addWidget(searchBox);
        topBarLayout->addStretch();
        topBarLayout->addWidget(minBtn);
        topBarLayout->addWidget(maxBtn);
        topBarLayout->addWidget(closeBtn);

        initSongList();
        
        playAndPauseBtn = new IconButton(":icons/playing.svg", ":icons/pause.svg", "PlayAndPause", 10, this);
        preBtn = new customIcon(":icons/pre.svg", "Pre", 10, this);
        nextBtn = new customIcon(":icons/next.svg", "Next", 10, this);
        playModel = new customIcon(":icons/randomplay.svg", "Random", 10, this);
        soundBtnTest = new MusicPlayWidget::StrokeHoverButton(":icons/sound.svg",QColor(0,255,0),this);
        playlist =new MusicPlayWidget::StrokeHoverButton(":icons/playlist.svg",QColor(0,255,0),this);
        loveSongBtn = new MusicPlayWidget::StrokeHoverButton(":icons/unlove.svg",QColor(0,255,0),this);
        loadSongBtn = new MusicPlayWidget::StrokeHoverButton(":icons/loadsong.svg",QColor(0,255,0),this);
        playingCover = new MusicPlayWidget::NowPlayingCover(":pics/donadona.png", ":pics/coverhover.svg", this);
        scrollText =new MusicPlayWidget::ScrollTextWidget("崩坏世界的歌姬-小林未郁",this);
        musicPlayWidget =new MusicPlayWidget::MusicPlayWidget(playingCover,scrollText,this);
        musicPlayWidget->addItem(loveSongBtn);
        musicPlayWidget->addItem(loadSongBtn);
        playAndPauseBtn->setFixedSize(30, 30);
        preBtn->setFixedSize(30, 30);
        nextBtn->setFixedSize(30, 30);
        playModel->setFixedSize(30, 30);
        soundBtnTest->setFixedSize(20, 20);
        scrollText->setFixedSize(150,10);
        loveSongBtn->setFixedSize(20,20);
        loadSongBtn->setFixedSize(18,18);
        bottomBarMidLayout = new QHBoxLayout(rbBar);
        bottomBarMidLayout->setSpacing(15);
        bottomBarMidLayout->addWidget(musicPlayWidget);
        bottomBarMidLayout->addStretch(1);
        bottomBarMidLayout->addWidget(playModel);
        bottomBarMidLayout->addWidget(preBtn);
        bottomBarMidLayout->addWidget(playAndPauseBtn);
        bottomBarMidLayout->addWidget(nextBtn);
        bottomBarMidLayout->addStretch(1);
        bottomBarMidLayout->addWidget(soundBtnTest);
        bottomBarMidLayout->addWidget(playlist);

        loveBtn = new SingleSelectItem(":icons/love.svg", "我喜欢", this);
        loadBtn = new SingleSelectItem(":icons/load.svg", "本地和下载",this);
        loveBtn->setFixedHeight(40);
        loadBtn->setFixedHeight(40);
        leftPageLayout = new QVBoxLayout(leftPage);
        leftPageLayout->setContentsMargins(20, 75, 20, 200);
        myMusic = new SingleSelectGroup("我的音乐");
        myMusic->addItem(loveBtn);
        myMusic->addItem(loadBtn);
        displayBtn=new MusicPlayWidget::StrokeHoverButton(":icons/expand.svg",QColor(Qt::black),this);
        displayBtn->setFixedSize(15,15);
        songMenuSingleSelectGroup=new SongMenu::SongMenuSingleSelectGroup("收藏的歌单",this);
        songMenuSingleSelectGroup->addHeaderButton(displayBtn);
        testItem1=new SongMenu::SongMenuSingleSelectItem("崩坏三",10,this);
        testItem2=new SongMenu::SongMenuSingleSelectItem("原神",10,this);
        testItem1->setFixedHeight(40);
        testItem2->setFixedHeight(40);
        songMenuSingleSelectGroup->addItem(testItem1);
        songMenuSingleSelectGroup->addItem(testItem2);
        leftPageLayout->addWidget(myMusic);
        leftPageLayout->addWidget(songMenuSingleSelectGroup);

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
    QWidget *rTopMidContainWidget;
    QWidget *rbBar;
    QVBoxLayout *rTopMidContainLayout;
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
    MusicPlayWidget::StrokeHoverButton *soundBtnTest;
    MusicPlayWidget::StrokeHoverButton *playlist;
    QVBoxLayout *leftPageLayout;
    SingleSelectGroup *myMusic;
    SingleSelectItem *loveBtn;
    SingleSelectItem *loadBtn;
    MusicPlayWidget::NowPlayingCover *playingCover;
    MusicPlayWidget::ScrollTextWidget *scrollText;
    MusicPlayWidget::StrokeHoverButton *loveSongBtn;
    MusicPlayWidget::StrokeHoverButton *loadSongBtn;
    MusicPlayWidget::MusicPlayWidget *musicPlayWidget;
    MusicPlayWidget::StrokeHoverButton *displayBtn;
    SongMenu::SongMenuSingleSelectGroup  *songMenuSingleSelectGroup;
    SongMenu::SongMenuSingleSelectItem  *testItem1;
    SongMenu::SongMenuSingleSelectItem  *testItem2;
    MusicPlayWidget::StrokeHoverButton *goBack;
    MusicPlayWidget::StrokeHoverButton *goAhead;
    QTableWidget *tableWidget;
    HoveredRowItemDelegate *delegate;
    SearchBox *searchBox;
    QPoint dragPos;
    bool dragging = false;
    void initSongList();
};
void MainWindow::initSongList(){

    tableWidget=new QTableWidget(rMidmainWidget);
    tableWidget->setColumnCount(7);
    tableWidget->setRowCount(100);
    QVBoxLayout* midLayout = new QVBoxLayout(rMidmainWidget);
    midLayout->setContentsMargins(10, 10, 10, 10);
    midLayout->addWidget(tableWidget);
    tableWidget->verticalHeader()->setDefaultSectionSize(60);//设置默认行高为60
    
    // 添加示例数据
    QStringList headers;
    headers << "歌曲名/歌手" << "" << "" << "" << "" << "专辑" << "时长";
    tableWidget->setHorizontalHeaderLabels(headers);
    
    // 表头样式（无边框）
    tableWidget->horizontalHeader()->setStyleSheet(
        "QHeaderView::section {"
        "    border: none;"
        "    background-color: #f5f5f5;"
        "    padding: 8px 4px;"
        "    font-weight: bold;"
        "}"
    );
    
    // 隐藏垂直表头（行号）
    tableWidget->verticalHeader()->setVisible(false);
    // 隐藏表格内部的网格线
    tableWidget->setShowGrid(false);
    // 取消表格边框
    tableWidget->setFrameStyle(QFrame::NoFrame);
    // 调整列宽（注意：不要再用全局的 setSectionResizeMode）
    QHeaderView* header = tableWidget->horizontalHeader();
    header->setSectionResizeMode(0, QHeaderView::Stretch);   // 歌曲列拉伸
    header->setSectionResizeMode(1, QHeaderView::Fixed);     // 收藏图标列固定
    header->setSectionResizeMode(2, QHeaderView::Fixed);     // 下载图标列固定
    header->setSectionResizeMode(3, QHeaderView::Fixed);     // 添加图标列固定
    header->setSectionResizeMode(4, QHeaderView::Fixed);     // 其他图标列固定
    header->setSectionResizeMode(5, QHeaderView::Stretch);   // 专辑列拉伸
    header->setSectionResizeMode(6, QHeaderView::Fixed);     // 时长列固定
   
    
    // 设置固定列的宽度
    int iconColWidth = 60;  // 建议宽一点，方便点击
    for(int i = 1; i <= 4; i++) {
        tableWidget->setColumnWidth(i, iconColWidth);
    }
    tableWidget->setColumnWidth(6, 80);
    
    //设置图标
    QIcon loveIcon(":/resource/love.png");
    QIcon downloadIcon(":/resource/download.png");
    QIcon addIcon(":/resource/add.png");
    QIcon moreIcon(":/resource/more.png");

    tableWidget->setIconSize(QSize(24, 24)); 
    // 添加数据
    for(int i = 0; i < 100; i++) {
        tableWidget->setItem(i, 0, new QTableWidgetItem(QString("歌曲/歌手 %1").arg(i+1)));
         // 收藏图标
        QTableWidgetItem *loveItem = new QTableWidgetItem();
        loveItem->setIcon(loveIcon);
        loveItem->setSizeHint(QSize(40, 40));  // 告诉表格这个项需要至少 40x40
        tableWidget->setItem(i, 1, loveItem);
        
        // 下载图标
        QTableWidgetItem *downloadItem = new QTableWidgetItem();
        downloadItem->setIcon(downloadIcon);
        downloadItem->setSizeHint(QSize(40, 40));
        tableWidget->setItem(i, 2, downloadItem);
        
        // 添加图标
        QTableWidgetItem *addItem = new QTableWidgetItem();
        addItem->setIcon(addIcon);
        addItem->setSizeHint(QSize(40, 40));
        tableWidget->setItem(i, 3, addItem);
        
        // 更多图标
        QTableWidgetItem *moreItem = new QTableWidgetItem();
        moreItem->setIcon(moreIcon);
        moreItem->setSizeHint(QSize(40, 40));
        tableWidget->setItem(i, 4, moreItem);
        tableWidget->setItem(i, 5, new QTableWidgetItem(QString("专辑%1").arg(i+1)));
        tableWidget->setItem(i, 6, new QTableWidgetItem(QString("3:30")));
        // 让图标列的文字居中
        for(int col = 1; col <= 4; col++) {
            tableWidget->item(i, col)->setTextAlignment(Qt::AlignCenter);
        }
    }
    
    // 启用整行选中和 hover 效果
    tableWidget->setSelectionBehavior(QAbstractItemView::SelectRows);
    tableWidget->setSelectionMode(QAbstractItemView::SingleSelection);
    tableWidget->setMouseTracking(true);
    
    // 使用自定义委托实现整行 hover 高亮
    delegate = new HoveredRowItemDelegate(&tableWidget);
    delegate->setHoverCssColor("#EFEFEF");      // hover 浅蓝色
    delegate->setSelectedCssColor("#DEDEDE");   // 选中浅蓝色
    tableWidget->setItemDelegate(delegate);
    
    // 连接信号实现 hover 效果
    // 修正信号槽连接（去掉 &）
    connect(tableWidget, &QTableWidget::entered, this, [this](const QModelIndex &index){
        if(delegate) {
            delegate->setHoveredRow(index.row());
            tableWidget->viewport()->update();
        }
    });
    
    connect(tableWidget, &QTableWidget::viewportEntered, this, [this](){
        if(delegate) {
            delegate->setHoveredRow(-1);
            tableWidget->viewport()->update();
        }
    });
}