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

    // chengmiaoPlayer实例通过getInstance获取
    chengmiaoPlayer* chengmiaoPlayer = chengmiaoPlayer::getInstance();
    chengmiaoPlayer->show();
    return a.exec();
}
