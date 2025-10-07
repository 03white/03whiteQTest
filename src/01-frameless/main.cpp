#include"frameless.h"
int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    FramelessWindow window;
    window.setWindowTitle("无边框圆角窗口示例");
    window.show(); 
    return app.exec();
}