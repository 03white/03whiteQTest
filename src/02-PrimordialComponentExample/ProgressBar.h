#pragma once
#include<QWidget>
#include<QProgressBar>
void test(QWidget *widget){
    QProgressBar *progressBar = new QProgressBar(widget);
    // 假设你有一个 QProgressBar 对象指针 progressBar
    progressBar->setStyleSheet(
    "QProgressBar {"
    "    border: none;"                    // 无边框
    "    background-color: rgba(200, 200, 200, 100);" // 半透灰背景
    "    height: 4px;"                      // 控制进度条高度
    "    border-radius: 2px;"               // 圆角半径是高度的一半，变成胶囊
    "}"
    "QProgressBar::chunk {"
    "    background-color: #161e1f;"        // QQ音乐标志性的青色
    "    border-radius: 2px;"               // 让进度块也是圆角
    "}"
    // 如果你想隐藏中间的百分比文字
    // "QProgressBar {"
    // "    text-align: center;"
    // "    color: transparent;"
    // "}"
    );
    progressBar->setFixedSize(300,2);
    progressBar->setRange(0, 100);
    progressBar->setValue(50);
    progressBar->move(100,200);
}