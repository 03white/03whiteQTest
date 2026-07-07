#include <QApplication>
#include <QWidget>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QStyledItemDelegate>
#include <QHeaderView>
#include "hoverrowitemdelegate.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    
    QWidget w;
    w.resize(800, 600);
    
    QTableWidget tableWidget(&w);
    tableWidget.setColumnCount(7);
    tableWidget.setRowCount(100);
    tableWidget.setGeometry(10, 10, 780, 580);
    tableWidget.verticalHeader()->setDefaultSectionSize(60);//设置默认行高为60
    
    // 添加示例数据
    QStringList headers;
    headers << "歌曲名/歌手" << "" << "" << "" << "" << "专辑" << "时长";
    tableWidget.setHorizontalHeaderLabels(headers);
    
    // 表头样式（无边框）
    tableWidget.horizontalHeader()->setStyleSheet(
        "QHeaderView::section {"
        "    border: none;"
        "    background-color: #f5f5f5;"
        "    padding: 8px 4px;"
        "    font-weight: bold;"
        "}"
    );
    
    // 隐藏垂直表头（行号）
    tableWidget.verticalHeader()->setVisible(false);
    // 隐藏表格内部的网格线
    tableWidget.setShowGrid(false);
    // 取消表格边框
    tableWidget.setFrameStyle(QFrame::NoFrame);
    // 调整列宽（注意：不要再用全局的 setSectionResizeMode）
    QHeaderView* header = tableWidget.horizontalHeader();
    header->setSectionResizeMode(0, QHeaderView::Stretch);   // 歌曲列拉伸
    header->setSectionResizeMode(1, QHeaderView::Fixed);     // 收藏图标列固定
    header->setSectionResizeMode(2, QHeaderView::Fixed);     // 下载图标列固定
    header->setSectionResizeMode(3, QHeaderView::Fixed);     // 添加图标列固定
    header->setSectionResizeMode(4, QHeaderView::Fixed);     // 其他图标列固定
    header->setSectionResizeMode(5, QHeaderView::Stretch);   // 专辑列拉伸
    header->setSectionResizeMode(6, QHeaderView::Fixed);     // 时长列固定
   
    
    // 设置固定列的宽度
    int iconColWidth = 60;  // 建议宽一点，方便点击
    for(int i = 1; i <= 4; i++) {
        tableWidget.setColumnWidth(i, iconColWidth);
    }
    tableWidget.setColumnWidth(6, 80);
    
    //设置图标
    QIcon loveIcon(":/resource/love.png");
    QIcon downloadIcon(":/resource/download.png");
    QIcon addIcon(":/resource/add.png");
    QIcon moreIcon(":/resource/more.png");

    tableWidget.setIconSize(QSize(24, 24)); 
    // 添加数据
    for(int i = 0; i < 100; i++) {
        tableWidget.setItem(i, 0, new QTableWidgetItem(QString("歌曲/歌手 %1").arg(i+1)));
         // 收藏图标
        QTableWidgetItem *loveItem = new QTableWidgetItem();
        loveItem->setIcon(loveIcon);
        loveItem->setSizeHint(QSize(40, 40));  // 告诉表格这个项需要至少 40x40
        tableWidget.setItem(i, 1, loveItem);
        
        // 下载图标
        QTableWidgetItem *downloadItem = new QTableWidgetItem();
        downloadItem->setIcon(downloadIcon);
        downloadItem->setSizeHint(QSize(40, 40));
        tableWidget.setItem(i, 2, downloadItem);
        
        // 添加图标
        QTableWidgetItem *addItem = new QTableWidgetItem();
        addItem->setIcon(addIcon);
        addItem->setSizeHint(QSize(40, 40));
        tableWidget.setItem(i, 3, addItem);
        
        // 更多图标
        QTableWidgetItem *moreItem = new QTableWidgetItem();
        moreItem->setIcon(moreIcon);
        moreItem->setSizeHint(QSize(40, 40));
        tableWidget.setItem(i, 4, moreItem);
        tableWidget.setItem(i, 5, new QTableWidgetItem(QString("专辑%1").arg(i+1)));
        tableWidget.setItem(i, 6, new QTableWidgetItem(QString("3:30")));
        // 让图标列的文字居中
        for(int col = 1; col <= 4; col++) {
            tableWidget.item(i, col)->setTextAlignment(Qt::AlignCenter);
        }
    }
    
    // 启用整行选中和 hover 效果
    tableWidget.setSelectionBehavior(QAbstractItemView::SelectRows);
    tableWidget.setSelectionMode(QAbstractItemView::SingleSelection);
    tableWidget.setMouseTracking(true);
    
    // 使用自定义委托实现整行 hover 高亮
    auto delegate = new HoveredRowItemDelegate(&tableWidget);
    delegate->setHoverCssColor("#EFEFEF");      // hover 浅蓝色
    delegate->setSelectedCssColor("#DEDEDE");   // 选中浅蓝色
    tableWidget.setItemDelegate(delegate);
    
    // 连接信号实现 hover 效果
    QObject::connect(&tableWidget, &QTableView::entered, [&tableWidget, delegate](const QModelIndex &index){
        delegate->setHoveredRow(index.row());
        tableWidget.viewport()->update();
    });
    
    QObject::connect(&tableWidget, &QTableView::viewportEntered, [&tableWidget, delegate](){
        delegate->setHoveredRow(-1);
        tableWidget.viewport()->update();
    });
    
    w.show();
    return app.exec();
}