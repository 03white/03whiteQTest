#pragma once
#include <QWidget>
#include <QHBoxLayout>
#include "components/strokehoverbutton.h"
#include "components/searchBox.h"

class TopBar : public QWidget
{
    Q_OBJECT
public:
    explicit TopBar(QWidget *parent = nullptr);
signals:
    void backClicked();
    void forwardClicked();
    void minimizeClicked();
    void maximizeClicked();
    void closeClicked();
private:
    void setupUI();
    QHBoxLayout *mainLayout_;
    MusicPlayWidget::StrokeHoverButton *backBtn_;
    MusicPlayWidget::StrokeHoverButton *forwardBtn_;
    SearchBox *searchBox_;
    MusicPlayWidget::StrokeHoverButton *minimizeBtn_;
    MusicPlayWidget::StrokeHoverButton *maximizeBtn_;
    MusicPlayWidget::StrokeHoverButton *closeBtn_;
    bool maximized_ = false;  // 跟踪最大化状态，用于切换图标
};
