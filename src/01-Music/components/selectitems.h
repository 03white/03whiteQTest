#pragma once
#include "selectableitem.h"
#include "strokehoverbutton.h"
#include <QPushButton>
#include <QPainter>
#include <QPixmap>
#include <QHBoxLayout>
#include <QSvgRenderer>

/*
    NavItem       — 图标+文字，NavPanel 用
    TextButton    — 纯文字按钮（PlaylistHeader 用）
    PlaylistItem  — 纯文字，PlaylistPanel 用
    PlaylistHeader — 歌单分组标题（自建歌单 | 收藏歌单）

    互斥选择不再由 Group 管理，统一交给 SelectionManager。
*/

// ============ NavItem : 图标+文字 ============
class NavItem : public SelectableItem
{
    Q_OBJECT
public:
    explicit NavItem(QWidget *parent = nullptr);
    NavItem(const QString &svgPath, const QString &text, QWidget *parent = nullptr);

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    qreal widgetRatio_;
    QPixmap *svgPixmap_;
    QString svgPath_;
    QString text_;
    void init();
};

// ============ TextButton : 纯文字按钮（PlaylistHeader 用）============
class TextButton : public QPushButton
{
    Q_OBJECT
public:
    TextButton(QString text = "", QWidget *parent = nullptr);

protected:
    void paintEvent(QPaintEvent *event) override;
    void enterEvent(QEnterEvent *event) override;
    void leaveEvent(QEvent *event) override;

private:
    QString text_;
    QFont font_;
    QColor textColor_;
    QColor hoveredColor_;
    QColor defaultColor_;
};

// ============ PlaylistItem : 纯文字 ============
class PlaylistItem : public SelectableItem
{
    Q_OBJECT
public:
    PlaylistItem(QString text = "", qint32 radius = 0, QWidget *parent = nullptr);
protected:
    void paintEvent(QPaintEvent *event) override;
private:
    QString text_;
    void init();
};

// ============ PlaylistHeader : 歌单分组标题 ============
class PlaylistHeader : public QWidget
{
    Q_OBJECT
public:
    PlaylistHeader(QString prompt = "", QWidget *parent = nullptr);
    void addButton(MusicPlayWidget::StrokeHoverButton *button);

private:
    TextButton *promptButton_;
    QVector<MusicPlayWidget::StrokeHoverButton *> iconButtonList_;
    QHBoxLayout *layout_;
};
