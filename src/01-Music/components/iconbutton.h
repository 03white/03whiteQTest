#pragma once
#include"customIcon.h"
class IconButton : public customIcon {
    Q_OBJECT
public:
    IconButton(QString iconPath, QString alternateIconPath = "", QString hint = "", int r = 0, QWidget* parent = nullptr);
    IconButton(const QPixmap &icon, const QPixmap &alternateIcon, QString hint = "", int r = 0, QWidget* parent = nullptr);
    
    void setAlternateIcon(const QString &iconPath);
    void setAlternateIcon(const QPixmap &icon);
    bool isUsingMainIcon() const { return useMainIcon; }
    void toggleIcons();

protected:
    void mousePressEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event)override;
private:
    QPixmap* anoImag = nullptr;           // 位图模式备用图标（向后兼容）
    QSvgRenderer *altSvgRenderer_ = nullptr; // SVG 模式备用渲染器
    bool useMainIcon; // 当前是否使用主图标
    QString mainIconPath; // 主图标路径（用于重新加载）
    QString alternateIconPath; // 备用图标路径（用于重新加载）

    void loadAlternateIcon();
};
