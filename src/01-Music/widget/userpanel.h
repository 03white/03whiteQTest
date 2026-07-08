#pragma once
#include <QWidget>
#include <QPushButton>
#include <QLabel>

class UserPanel : public QWidget
{
    Q_OBJECT
public:
    explicit UserPanel(QWidget *parent = nullptr);

    void setAvatar(const QPixmap &pixmap);

signals:
    void clicked();

private:
    void setupUI();

    QPushButton *avatarBtn_;   // 圆形头像按钮
};
