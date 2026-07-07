#include <QStyledItemDelegate>
#include <QTableWidget>

class HoveredRowItemDelegate : public QStyledItemDelegate
{
public:
    explicit HoveredRowItemDelegate(QTableWidget *parent = nullptr);

    void setHoveredRow(int row);
    void setHoverCssColor(const QString &cssColor);
    void setSelectedCssColor(const QString &cssColor);

protected:
    void paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const override;

private:
    const QTableWidget *tableWidget{};
    mutable int hoveredRow = -1; // 记录当前 hover 行，mutable 允许 const paint 修改
    mutable QColor hoverColor = QColor(245, 245, 245, 180);
    mutable QColor selectedColor = QColor(220, 220, 220, 200);
};
