#include "chengmiaoplayerserver.h"
#include "ui_chengmiaoplayerserver.h"

chengmiaoPlayerServer::chengmiaoPlayerServer(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::chengmiaoPlayerServer)
{
    ui->setupUi(this);
}

chengmiaoPlayerServer::~chengmiaoPlayerServer()
{
    delete ui;
}
