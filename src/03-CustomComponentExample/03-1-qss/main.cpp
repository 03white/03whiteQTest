#include<QFile>
#include<QMainWindow>
#include<QPushButton>
#include<QLineEdit>
#include<QTextEdit>
#include<QApplication>
int main(int argc,char *argv[]){
    QApplication app(argc,argv);
    QString qss;
    QFile file(":/qss/MacOS.qss");
    file.open(QFile::ReadOnly);
    qss=file.readAll();
    file.close();
    app.setStyleSheet(qss);
    QMainWindow widget;
    widget.resize(800,600);
    QPushButton btn1("我喜欢",&widget);
    QLineEdit line(&widget);
    QTextEdit text(&widget);
    line.move(400,400);
    btn1.move(10,10);
    text.move(100,100);
    widget.show();
    return app.exec();
}