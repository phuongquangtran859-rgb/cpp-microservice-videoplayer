#include "chengmiaoplayerserver.h"
#include "httpserver.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    // 启动Http服务器
    HttpServer* httpServer = HttpServer::getInstance();
    if (!httpServer->init())
    {
        LOG() << "HTTP服务器启动失败!";
        return -1;
    }
    LOG() << "HTTP服务器启动成功";

    chengmiaoPlayerServer w;
    w.show();
    return QApplication::exec();
}
