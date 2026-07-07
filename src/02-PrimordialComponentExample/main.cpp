#include<QApplication>
#include "ProgressBar.h"
#include "TreeWidget.h"
#include "framelesswindow.h"
#include "tableWidget.h"
int main(int argc,char *argv[]){
    QApplication app(argc,argv);
    QWidget widget;
    widget.resize(1046,682);
    test01(&widget);
    widget.show();
    return app.exec();
}