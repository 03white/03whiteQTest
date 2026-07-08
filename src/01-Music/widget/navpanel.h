#pragma once
#include <QWidget>

class SelectionManager;

class NavPanel : public QWidget
{
    Q_OBJECT
public:
    explicit NavPanel(SelectionManager *manager, QWidget *parent = nullptr);
};
