#include"widget/mainWindow.h"
int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    MainWindow window;
    window.setWindowTitle("无边框圆角窗口示例");
    window.show(); 
    return app.exec();
}