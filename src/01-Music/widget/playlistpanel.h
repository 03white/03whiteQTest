#pragma once
#include <QWidget>

class SelectionManager;

class PlaylistPanel : public QWidget
{
    Q_OBJECT
public:
    explicit PlaylistPanel(SelectionManager *manager, QWidget *parent = nullptr);
};
