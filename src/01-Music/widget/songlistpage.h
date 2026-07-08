#pragma once
#include <QWidget>
#include <QTableWidget>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QHeaderView>

class HoveredRowItemDelegate;

/*
    通用歌曲列表页面 — QQ 音乐风格
    配合 HoveredRowItemDelegate（图标列 1-4，hover/选中时可见）

    列布局：
    - Col 0: #           — 始终可见
    - Col 1: 播放         — hover/选中时可见
    - Col 2: 喜欢         — hover/选中时可见
    - Col 3: 下载         — hover/选中时可见
    - Col 4: 更多         — hover/选中时可见
    - Col 5: 歌曲标题     — 始终可见
    - Col 6: 歌手         — 始终可见
    - Col 7: 专辑         — 始终可见
    - Col 8: 时长         — 始终可见
*/
class SongListPage : public QWidget
{
    Q_OBJECT
public:
    explicit SongListPage(const QString &title, QWidget *parent = nullptr);

    void setTitle(const QString &title);
    QString title() const { return titleLabel_->text(); }
    QTableWidget *table() const { return songTable_; }

protected:
    bool eventFilter(QObject *watched, QEvent *event) override;

private:
    void setupUI();
    void setupTable();
    void loadMockData();

    QLabel *titleLabel_;
    QTableWidget *songTable_;
    HoveredRowItemDelegate *delegate_;

    enum Column {
        ColIndex    = 0,
        ColPlay     = 1,
        ColLike     = 2,
        ColDownload = 3,
        ColMore     = 4,
        ColTitle    = 5,
        ColArtist   = 6,
        ColAlbum    = 7,
        ColDuration = 8,
        ColCount    = 9
    };
};
