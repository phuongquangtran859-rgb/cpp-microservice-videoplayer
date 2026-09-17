#include "startuppage.h"
#include <QLabel>
#include <QTimer>

StartupPage::StartupPage(QDialog *parent)
    : QDialog{parent}
{
    // Qt::FramelessWindowHint: 去掉窗口的边框，既没有标题栏
    // Qt::Tool: 将窗口设置为工具窗口，图标不在标题栏显示
    setWindowFlags(Qt::FramelessWindowHint | Qt::Tool);
    setFixedSize(1450, 860);
    setStyleSheet("background-color : #FFFFFF");

    // 在窗口中显示图片
    QLabel* imageLabel = new QLabel(this);
    imageLabel->setPixmap(QPixmap(":/images/startupPage/biteshipin.png"));
    imageLabel->move(524, 374);
}

void StartupPage::startTimer()
{
    QTimer* timer = new QTimer();
    connect(timer, &QTimer::timeout, this, [=]{
        timer->stop();
        delete timer;
        close();
    });

    timer->start(2000);

    // 完成用户的自动登录 获取用户的个人信息--todo
}