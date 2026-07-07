#include <QApplication>
#include <QWidget>
#include <QStackedWidget>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    // 1. 创建主窗口
    QWidget window;
    window.setWindowTitle("QStackedWidget 示例");

    // 2. 创建堆叠窗口对象
    QStackedWidget *stackedWidget = new QStackedWidget();

    // 3. 创建并填充页面1
    QWidget *page1 = new QWidget();
    QVBoxLayout *layout1 = new QVBoxLayout(page1);
    layout1->addWidget(new QLabel("这是第一个页面"));
    layout1->addWidget(new QPushButton("页面1的按钮"));

    // 4. 创建并填充页面2
    QWidget *page2 = new QWidget();
    QVBoxLayout *layout2 = new QVBoxLayout(page2);
    layout2->addWidget(new QLabel("这是第二个页面"));
    layout2->addWidget(new QPushButton("页面2的按钮"));

    // 5. 将页面添加到堆叠窗口
    stackedWidget->addWidget(page1);
    stackedWidget->addWidget(page2);

    // 6. 创建切换页面的按钮
    QPushButton *prevButton = new QPushButton("上一个");
    QPushButton *nextButton = new QPushButton("下一个");

    // 连接按钮的点击信号到切换页面的槽函数
    // 注意：这里使用了Lambda表达式，让代码更简洁
    QObject::connect(prevButton, &QPushButton::clicked, [stackedWidget]() {
        int currentIndex = stackedWidget->currentIndex();
        int totalCount = stackedWidget->count();
        // 计算上一个页面的索引，实现循环切换
        int prevIndex = (currentIndex - 1 + totalCount) % totalCount;
        stackedWidget->setCurrentIndex(prevIndex);
    });

    QObject::connect(nextButton, &QPushButton::clicked, [stackedWidget]() {
        int currentIndex = stackedWidget->currentIndex();
        int totalCount = stackedWidget->count();
        // 计算下一个页面的索引，实现循环切换
        int nextIndex = (currentIndex + 1) % totalCount;
        stackedWidget->setCurrentIndex(nextIndex);
    });

    // 7. 布局管理
    QVBoxLayout *mainLayout = new QVBoxLayout();
    mainLayout->addWidget(stackedWidget); // 堆叠窗口占主要区域

    QHBoxLayout *buttonLayout = new QHBoxLayout();
    buttonLayout->addWidget(prevButton);
    buttonLayout->addWidget(nextButton);
    mainLayout->addLayout(buttonLayout); // 按钮放在底部

    window.setLayout(mainLayout);
    window.resize(300, 200);
    window.show();

    return app.exec();
}