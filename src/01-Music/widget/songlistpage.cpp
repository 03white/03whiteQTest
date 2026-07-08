#include "songlistpage.h"
#include "components/hoverrowitemdelegate.h"
#include <QFont>
#include <QMouseEvent>
#include <QScrollBar>

SongListPage::SongListPage(const QString &title, QWidget *parent)
    : QWidget(parent)
{
    setupUI();
    setTitle(title);
    loadMockData();
}

void SongListPage::setupUI()
{
    auto *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);

    // ---- 顶部标题栏 ----
    auto *headerBar = new QWidget(this);
    headerBar->setFixedHeight(50);
    headerBar->setStyleSheet("background: transparent;");
    auto *headerLayout = new QHBoxLayout(headerBar);
    headerLayout->setContentsMargins(20, 0, 20, 0);
    headerLayout->setSpacing(12);

    titleLabel_ = new QLabel(headerBar);
    QFont titleFont("Microsoft YaHei", 16, QFont::Bold);
    titleLabel_->setFont(titleFont);
    titleLabel_->setStyleSheet("color: #333;");
    headerLayout->addWidget(titleLabel_);
    headerLayout->addStretch();

    mainLayout->addWidget(headerBar);

    // ---- 歌曲表格 ----
    setupTable();
    mainLayout->addWidget(songTable_, 1);
}

void SongListPage::setupTable()
{
    songTable_ = new QTableWidget(this);
    songTable_->setColumnCount(ColCount);

    // 表头：图标列留空，只给文本列命名
    QStringList headers;
    headers << "" << "" << "" << "" << "" << "歌曲标题" << "歌手" << "专辑" << "时长";
    songTable_->setHorizontalHeaderLabels(headers);

    // 列宽
    songTable_->setColumnWidth(ColIndex,    40);
    songTable_->setColumnWidth(ColPlay,     30);
    songTable_->setColumnWidth(ColLike,     30);
    songTable_->setColumnWidth(ColDownload, 30);
    songTable_->setColumnWidth(ColMore,     30);
    songTable_->setColumnWidth(ColTitle,   260);
    songTable_->setColumnWidth(ColArtist,  150);
    songTable_->setColumnWidth(ColAlbum,   170);
    songTable_->setColumnWidth(ColDuration, 60);

    // 表格属性
    songTable_->setSelectionBehavior(QAbstractItemView::SelectRows);
    songTable_->setSelectionMode(QAbstractItemView::SingleSelection);
    songTable_->setEditTriggers(QAbstractItemView::NoEditTriggers);
    songTable_->setShowGrid(false);
    songTable_->verticalHeader()->setVisible(false);
    songTable_->horizontalHeader()->setDefaultAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    songTable_->horizontalHeader()->setHighlightSections(false);
    songTable_->setFocusPolicy(Qt::NoFocus);
    songTable_->setMouseTracking(true);
    songTable_->setVerticalScrollMode(QAbstractItemView::ScrollPerPixel);

    songTable_->verticalHeader()->setDefaultSectionSize(42);
    songTable_->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    // ---- Delegate ----
    delegate_ = new HoveredRowItemDelegate(songTable_);
    delegate_->setHoverCssColor("#F0F4F5");
    delegate_->setSelectedCssColor("#E3EDF0");
    songTable_->setItemDelegate(delegate_);

    // ---- 鼠标 hover 跟踪 ----
    songTable_->viewport()->installEventFilter(this);
    songTable_->viewport()->setMouseTracking(true);

    // ---- 样式 ----
    songTable_->setStyleSheet(
        "QTableWidget {"
        "  background: #FFF;"
        "  border: none;"
        "  font-family: 'Microsoft YaHei';"
        "  font-size: 13px;"
        "  color: #333;"
        "}"
        "QHeaderView::section {"
        "  background: #F6F6F6;"
        "  color: #999;"
        "  font-size: 12px;"
        "  font-weight: normal;"
        "  border: none;"
        "  border-bottom: 1px solid #EBEBEB;"
        "  padding: 6px 10px;"
        "}"
        "QScrollBar:vertical {"
        "  background: transparent;"
        "  width: 6px;"
        "}"
        "QScrollBar::handle:vertical {"
        "  background: #D0D0D0;"
        "  border-radius: 3px;"
        "  min-height: 40px;"
        "}"
        "QScrollBar::handle:vertical:hover {"
        "  background: #B0B0B0;"
        "}"
        "QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical {"
        "  height: 0px;"
        "}"
        "QScrollBar::add-page:vertical, QScrollBar::sub-page:vertical {"
        "  background: transparent;"
        "}"
    );
}

// ============ 鼠标 hover 跟踪 ============

bool SongListPage::eventFilter(QObject *watched, QEvent *event)
{
    if (watched == songTable_->viewport()) {
        if (event->type() == QEvent::MouseMove) {
            auto *me = static_cast<QMouseEvent *>(event);
            int row = songTable_->rowAt(me->pos().y());
            delegate_->setHoveredRow(row);
            songTable_->viewport()->update();
        } else if (event->type() == QEvent::Leave) {
            delegate_->setHoveredRow(-1);
            songTable_->viewport()->update();
        }
    }
    return QWidget::eventFilter(watched, event);
}

// ============ Mock 数据 ============

void SongListPage::loadMockData()
{
    struct Song {
        QString title;
        QString artist;
        QString album;
        QString duration;
    };

    QList<Song> songs = {
        {"晴天",          "周杰伦",  "叶惠美",         "4:29"},
        {"七里香",        "周杰伦",  "七里香",          "4:57"},
        {"夜曲",          "周杰伦",  "十一月的肖邦",    "3:51"},
        {"稻香",          "周杰伦",  "魔杰座",          "3:43"},
        {"青花瓷",        "周杰伦",  "我很忙",          "3:59"},
        {"告白气球",      "周杰伦",  "周杰伦的床边故事", "3:35"},
        {"简单爱",        "周杰伦",  "范特西",          "4:30"},
        {"东风破",        "周杰伦",  "叶惠美",         "5:15"},
        {"发如雪",        "周杰伦",  "十一月的肖邦",    "5:01"},
        {"听妈妈的话",    "周杰伦",  "依然范特西",      "4:25"},
        {"本草纲目",      "周杰伦",  "依然范特西",      "3:31"},
        {"烟花易冷",      "周杰伦",  "跨时代",          "4:24"},
    };

    songTable_->setRowCount(songs.size());

    QIcon playIcon(":/icons/playing.svg");
    QIcon likeIcon(":/icons/love.png");
    QIcon downloadIcon(":/icons/download.png");
    QIcon moreIcon(":/icons/more.png");

    for (int i = 0; i < songs.size(); ++i) {
        const auto &s = songs[i];

        // Col 0: 序号
        auto *idxItem = new QTableWidgetItem(QString::number(i + 1));
        idxItem->setTextAlignment(Qt::AlignCenter);
        idxItem->setForeground(QColor("#999"));
        songTable_->setItem(i, ColIndex, idxItem);

        // Col 1-4: 图标列（hover/选中时显示）
        auto *playItem = new QTableWidgetItem();
        playItem->setIcon(playIcon);
        songTable_->setItem(i, ColPlay, playItem);

        auto *likeItem = new QTableWidgetItem();
        likeItem->setIcon(likeIcon);
        songTable_->setItem(i, ColLike, likeItem);

        auto *dlItem = new QTableWidgetItem();
        dlItem->setIcon(downloadIcon);
        songTable_->setItem(i, ColDownload, dlItem);

        auto *moreItem = new QTableWidgetItem();
        moreItem->setIcon(moreIcon);
        songTable_->setItem(i, ColMore, moreItem);

        // Col 5: 歌曲标题
        auto *titleItem = new QTableWidgetItem(s.title);
        QFont titleFont("Microsoft YaHei", 12);
        titleItem->setFont(titleFont);
        songTable_->setItem(i, ColTitle, titleItem);

        // Col 6: 歌手
        auto *artistItem = new QTableWidgetItem(s.artist);
        artistItem->setForeground(QColor("#999"));
        songTable_->setItem(i, ColArtist, artistItem);

        // Col 7: 专辑
        auto *albumItem = new QTableWidgetItem(s.album);
        albumItem->setForeground(QColor("#999"));
        songTable_->setItem(i, ColAlbum, albumItem);

        // Col 8: 时长
        auto *durItem = new QTableWidgetItem(s.duration);
        durItem->setTextAlignment(Qt::AlignCenter);
        durItem->setForeground(QColor("#999"));
        songTable_->setItem(i, ColDuration, durItem);
    }
}

void SongListPage::setTitle(const QString &title)
{
    titleLabel_->setText("♫  " + title);
}
