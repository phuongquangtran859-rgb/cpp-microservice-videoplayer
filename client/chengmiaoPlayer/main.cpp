#include "chengmiaoplayer.h"

#include <QApplication>
#include "startuppage.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    // 先显示启动页
    // StartupPage startupPage;
    // startupPage.startTimer();
    // startupPage.exec();

    // 程序的主界面
    chengmiaoPlayer chengmiaoPlayer;
    chengmiaoPlayer.show();

    return a.exec();
}
