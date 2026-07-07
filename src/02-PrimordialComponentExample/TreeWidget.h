#pragma once
#include<QWidget>
#include<QTreeWidget>
void Test01(QWidget *widget){
    QTreeWidget* treeWidget=new QTreeWidget(widget);
    treeWidget->resize(300,600);
    treeWidget->setHeaderHidden(true);
     //创建顶层结点
    QTreeWidgetItem*liItem=new QTreeWidgetItem(QStringList()<<"创建的歌单");
    QTreeWidgetItem*minItem=new QTreeWidgetItem(QStringList()<<"收藏的gedan");
    //添加顶层结点
    treeWidget->addTopLevelItem(liItem);
    treeWidget->addTopLevelItem(minItem);
    //创建子节点
    QStringList song1;
    song1<<"song1";
    QTreeWidgetItem*li=new QTreeWidgetItem(song1);
    QStringList song2;
    song2<<"song2";
    QTreeWidgetItem*min=new QTreeWidgetItem(song2);

    //追加子节点在相应的顶层结点下
    liItem->addChild(li);
    minItem->addChild(min);
}
void Test02(QWidget *widget){
    QTreeWidgetItem *header=new QTreeWidgetItem;
}