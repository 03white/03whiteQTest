#pragma once
#include <QWidget>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QVBoxLayout>
#include <QHeaderView>
#include <QFont>
#include <QPalette>
#include <QColor>
#include <QBrush>
#include <QLabel>
#include <QScrollBar>

void test01(QWidget* widget) {
    // 设置窗口背景色
    widget->setStyleSheet("QWidget { background-color: #f8f8f8; }");
    
    // 创建表格控件
    QTableWidget* tableWidget = new QTableWidget(widget);
    
    // 设置表格基本属性
    tableWidget->setColumnCount(3);
    tableWidget->setRowCount(25);  // 设置25行数据，产生滚动条
    
    // 设置表头
    QStringList headers;
    headers << "歌名/歌手" << "专辑" << "时长";
    tableWidget->setHorizontalHeaderLabels(headers);
    
    // 设置列宽
    tableWidget->setColumnWidth(0, 500);
    tableWidget->setColumnWidth(1, 350);
    tableWidget->setColumnWidth(2, 100);
    
    // 设置行高
    tableWidget->verticalHeader()->setDefaultSectionSize(50);
    tableWidget->verticalHeader()->setVisible(false);  // 隐藏行号
    
    // 设置表头样式
    tableWidget->horizontalHeader()->setFixedHeight(40);
    tableWidget->horizontalHeader()->setDefaultAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    tableWidget->horizontalHeader()->setStretchLastSection(false);
    tableWidget->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Interactive);
    tableWidget->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Interactive);
    tableWidget->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Fixed);
    
    // 设置表格选择行为
    tableWidget->setSelectionBehavior(QAbstractItemView::SelectRows);
    tableWidget->setSelectionMode(QAbstractItemView::SingleSelection);
    tableWidget->setEditTriggers(QAbstractItemView::NoEditTriggers);
    tableWidget->setAlternatingRowColors(true);
    
    // 设置滚动条样式
    tableWidget->setStyleSheet(
        "QTableWidget {"
        "   background-color: white;"
        "   alternate-background-color: #fafafa;"
        "   gridline-color: transparent;"
        "   border: none;"
        "   outline: none;"
        "}"
        "QTableWidget::item {"
        "   padding: 8px 12px;"
        "   border: none;"
        "}"
        "QTableWidget::item:selected {"
        "   background-color: #e8f0fe;"
        "}"
        "QHeaderView::section {"
        "   background-color: #f8f8f8;"
        "   padding: 8px 12px;"
        "   border: none;"
        "   border-bottom: 1px solid #e8e8e8;"
        "   font-weight: normal;"
        "   color: #666666;"
        "}"
        "QScrollBar:vertical {"
        "   background: #f5f5f5;"
        "   width: 8px;"
        "   border-radius: 4px;"
        "}"
        "QScrollBar::handle:vertical {"
        "   background: #c0c0c0;"
        "   border-radius: 4px;"
        "   min-height: 20px;"
        "}"
        "QScrollBar::handle:vertical:hover {"
        "   background: #a0a0a0;"
        "}"
        "QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical {"
        "   height: 0px;"
        "}"
    );
    
    // 准备数据
    struct Song {
        QString songName;
        QString artist;
        QString album;
        QString duration;
        bool hasVIP;
        bool hasQuality;
    };
    
    QList<Song> songs = {
        {"星降の海 (StarrySea)", "日本群星 / Aqu3ra / 早見沙織", "超个女姬！", "04:13", false, true},
        {"oblivious", "Kalafina", "oblivious", "04:22", true, true},
        {"春色 (デザイアドライブ)", "3L", "幻想逐歌抄 -FantasticLive-", "04:31", false, true},
        {"一儿一 (World is Mine)", "supercell / 初音未来", "supercell", "04:13", false, true},
        {"一儿一 (World is Mine) (CPK! Remix)", "日本群星 / ryo / 夏吉三 / 早見沙織", "超个女姬！", "03:46", false, true},
        {"gDieDivilJIO", "根本真澄", "魔法少女/魔女裁判コンプリートオリジナルサウンドトラック", "03:49", false, true},
        {"", "近藤佑辅", "魔法少女/魔女裁判コンプリートオリジナルサウンドトラック", "04:07", false, false},
        {"全景声", "", "", "", false, false},
        {"Lemon", "米津玄師", "Lemon", "04:16", true, true},
        {"打上花火", "DAOKO / 米津玄師", "打上花火", "04:49", false, true},
        {"紅蓮華", "LiSA", "紅蓮華", "03:57", true, true},
        {"Unravel", "TK from 凛として時雨", "Fantastic", "04:00", false, true},
        {"Crying for Rain", "Minami", "Crying for Rain", "04:45", false, true},
        {"KICK BACK", "米津玄師", "KICK BACK", "03:13", true, true},
        {"アイドル", "YOASOBI", "アイドル", "03:33", true, true},
        {"夜に駆ける", "YOASOBI", "夜に駆ける", "04:21", false, true},
        {"怪物", "YOASOBI", "怪物", "03:26", false, true},
        {"群青", "YOASOBI", "群青", "04:08", false, true},
        {"向かい合って", "HigeDriver", "向かい合って", "04:12", false, true},
        {"カワキヲアメク", "美波", "カワキヲアメク", "04:10", false, true},
        {"青いベンチ", "ササノマリイ", "青いベンチ", "04:35", false, true},
        {"花に亡霊", "ヨルシカ", "花に亡霊", "04:02", false, true},
        {"だから僕は音楽を辞めた", "ヨルシカ", "だから僕は音楽を辞めた", "04:02", false, true},
        {"春を告げる", "yama", "春を告げる", "04:15", false, true},
        {"偽物", "ずっと真夜中でいいのに。", "偽物", "03:50", false, true}
    };
    
    // 填充数据
    for (int i = 0; i < songs.size() && i < tableWidget->rowCount(); i++) {
        // 构建歌名/歌手文本
        QString songText;
        if (!songs[i].songName.isEmpty()) {
            QString name = songs[i].songName;
            if (songs[i].hasVIP) {
                name += " VIP";
            }
            if (songs[i].hasQuality) {
                name += " [品母带]";
            }
            songText = name + "\n" + songs[i].artist;
        } else if (!songs[i].artist.isEmpty()) {
            songText = songs[i].artist;
        } else {
            songText = songs[i].album;
        }
        
        QTableWidgetItem* songItem = new QTableWidgetItem(songText);
        QFont songFont;
        if (!songs[i].songName.isEmpty()) {
            songFont.setPointSize(10);
            songFont.setWeight(QFont::Medium);
            songItem->setForeground(QBrush(QColor("#1a1a1a")));
        } else {
            songFont.setPointSize(9);
            songItem->setForeground(QBrush(QColor("#999999")));
        }
        songItem->setFont(songFont);
        tableWidget->setItem(i, 0, songItem);
        
        // 专辑
        QTableWidgetItem* albumItem = new QTableWidgetItem(songs[i].album);
        QFont albumFont;
        albumFont.setPointSize(9);
        albumItem->setFont(albumFont);
        albumItem->setForeground(QBrush(QColor("#666666")));
        tableWidget->setItem(i, 1, albumItem);
        
        // 时长
        QTableWidgetItem* durationItem = new QTableWidgetItem(songs[i].duration);
        durationItem->setFont(albumFont);
        durationItem->setForeground(QBrush(QColor("#999999")));
        durationItem->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
        tableWidget->setItem(i, 2, durationItem);
    }
    
    // 实现整行hover效果（使用样式表）
    tableWidget->setStyleSheet(
        tableWidget->styleSheet() +
        "QTableWidget::item:hover {"
        "   background-color: #f5f5f5;"
        "}"
        "QTableWidget::item:selected {"
        "   background-color: #e8f0fe;"
        "}"
    );
    
    // 关键：设置item的hover效果为整行
    // 通过设置selection行为已经实现了整行选择，hover效果也会整行显示
    tableWidget->setMouseTracking(true);
    
    // 移除焦点虚线框
    tableWidget->setFocusPolicy(Qt::NoFocus);
    
    // 设置表格最小宽度
    tableWidget->setMinimumWidth(1000);
    tableWidget->setMinimumHeight(400);
    
    // 创建布局
    QVBoxLayout* layout = new QVBoxLayout(widget);
    layout->setContentsMargins(20, 20, 20, 20);
    layout->setSpacing(0);
    layout->addWidget(tableWidget);
    widget->setLayout(layout);
    
    // 添加标题
    QLabel* titleLabel = new QLabel("音乐列表");
    titleLabel->setStyleSheet(
        "QLabel {"
        "   font-size: 18px;"
        "   font-weight: bold;"
        "   color: #1a1a1a;"
        "   margin-bottom: 12px;"
        "   padding-left: 4px;"
        "}"
    );
    layout->insertWidget(0, titleLabel);
    
    // 添加底部统计信息
    QLabel* countLabel = new QLabel(QString("共 %1 首歌曲").arg(songs.size()));
    countLabel->setStyleSheet(
        "QLabel {"
        "   font-size: 12px;"
        "   color: #999999;"
        "   margin-top: 12px;"
        "   padding-left: 4px;"
        "}"
    );
    layout->addWidget(countLabel);
}