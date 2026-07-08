#include "userpanel.h"
#include <QHBoxLayout>
#include <QPainter>
#include <QPainterPath>

UserPanel::UserPanel(QWidget *parent)
    : QWidget(parent)
{
    setFixedHeight(60);
    setupUI();
}

void UserPanel::setupUI()
{
    auto *mainLayout = new QHBoxLayout(this);
    mainLayout->setContentsMargins(5, 10, 5, 10);
    mainLayout->setSpacing(10);

    // ---- 圆形头像 ----
    avatarBtn_ = new QPushButton(this);
    avatarBtn_->setFixedSize(30, 30);
    avatarBtn_->setCursor(Qt::PointingHandCursor);
    avatarBtn_->setStyleSheet(
        "QPushButton {"
        "  background-color: #E0E0E0;"
        "  border: 1px solid #D0D0D0;"
        "  border-radius: 15px;"
        "}"
        "QPushButton:hover {"
        "  border-color: #010a04;"
        "}"
    );
    connect(avatarBtn_, &QPushButton::clicked, this, &UserPanel::clicked);
    mainLayout->addWidget(avatarBtn_);

    // ---- "点击登录" 文字 ----
    auto *label = new QLabel("点击登录", this);
    label->setStyleSheet(
        "color: #333;"
        "font-size: 13px;"
        "font-family: 'Microsoft YaHei';"
    );
    mainLayout->addWidget(label);

    mainLayout->addStretch();
}

void UserPanel::setAvatar(const QPixmap &pixmap)
{
    QPixmap rounded(30, 30);
    rounded.fill(Qt::transparent);
    QPainter painter(&rounded);
    painter.setRenderHint(QPainter::Antialiasing);
    QPainterPath path;
    path.addEllipse(0, 0, 30, 30);
    painter.setClipPath(path);
    painter.drawPixmap(0, 0, 30, 30,
                       pixmap.scaled(30, 30, Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation));
    avatarBtn_->setIcon(QIcon(rounded));
    avatarBtn_->setIconSize(QSize(30, 30));
    avatarBtn_->setStyleSheet(
        "QPushButton {"
        "  background-color: transparent;"
        "  border: 1px solid #D0D0D0;"
        "  border-radius: 15px;"
        "}"
        "QPushButton:hover {"
        "  border-color: #010a04;"
        "}"
    );
}
