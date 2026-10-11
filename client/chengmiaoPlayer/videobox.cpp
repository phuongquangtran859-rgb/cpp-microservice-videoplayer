#include "videobox.h"
#include "ui_videobox.h"
#include "util.h"
#include <QDir>

VideoBox::VideoBox(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::VideoBox)
{
    ui->setupUi(this);

    ui->delVideoBtn->hide();

    playerPage = new PlayerPage();

    // 给视频封面、视频标题控件安装事件拦截器
    ui->imageBox->installEventFilter(this);
    ui->videoTitle->installEventFilter(this);
}

VideoBox::~VideoBox()
{
    delete ui;
}

bool VideoBox::eventFilter(QObject *watched, QEvent *event)
{
    if (ui->imageBox == watched || ui->videoTitle == watched)
    {
        if (event->type() == QEvent::MouseButtonPress)
        {
            // 显示播放窗口
            onPlayClicked();
            return true;
        }
    }

    return QObject::eventFilter(watched, event);
}

void VideoBox::onPlayClicked()
{
    // 显示播放窗口
    playerPage->show();

    // mpv库测试，视频放在当前目录下videos目录中
    QDir dir = QDir::current(); // qtcreate中拿到的是exe所在目录
    dir.cdUp();
    dir.cdUp();
    QString videoPath = dir.absolutePath();
    videoPath += "/videos/111.m3u8";
    playerPage->startPlaying(videoPath);
}