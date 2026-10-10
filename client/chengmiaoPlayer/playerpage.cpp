#include "playerpage.h"
#include "ui_playerpage.h"
#include "login.h"
#include "toast.h"
#include <QMouseEvent>

PlayerPage::PlayerPage(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::PlayerPage)
{
    ui->setupUi(this);

    setWindowFlag(Qt::FramelessWindowHint);
    setAttribute(Qt::WA_ShowModal);

    volume = new Volume(this);
    playSpeed = new PlaySpeed(this);

    connect(ui->minBtn, &QPushButton::clicked, this, &QWidget::showMinimized);
    connect(ui->quitBtn, &QPushButton::clicked, this, &QWidget::close);
    connect(ui->volumeBtn, &QPushButton::clicked, this, &PlayerPage::onVolumeBtnClicked);
    connect(ui->speedBtn, &QPushButton::clicked, this, &PlayerPage::onSpeedBtnClicked);
    connect(ui->likeImageBtn, &QPushButton::clicked, this, &PlayerPage::onLkeImageBtnClicked);
}

PlayerPage::~PlayerPage()
{
    delete ui;
}

void PlayerPage::mousePressEvent(QMouseEvent *event)
{
    // 获取鼠标按下时相对于窗口的位置, 检测位置是否在窗口的head内部
    QPoint point = event->position().toPoint();
    if (ui->playHead->geometry().contains(point))
    {
        if (event->button() == Qt::LeftButton)
        {
            // 计算鼠标按下之后的全局坐标和窗口左上角的相对偏移
            // 在整个移动过程中, 该偏移不能发生改变
            dragPos = event->globalPosition().toPoint() - geometry().topLeft();
            return;
        }
    }

    QWidget::mousePressEvent(event);
}

void PlayerPage::mouseMoveEvent(QMouseEvent *event)
{
    QPoint point = event->position().toPoint();
    if (ui->playHead->geometry().contains(point))
    {
        if (event->buttons()  == Qt::LeftButton)
        {
            move(event->globalPosition().toPoint() - dragPos);
        }
    }

    QWidget::mousePressEvent(event);
}

void PlayerPage::onVolumeBtnClicked()
{
    // 获取播放窗口的左上角的坐标, 并将其转换为基于屏幕的坐标
    moveWindows(mapToGlobal(QPoint(0, 0)));
    volume->show();
}

void PlayerPage::onSpeedBtnClicked()
{
    moveWindows(mapToGlobal(QPoint(0, 0)));
    playSpeed->show();
}

void PlayerPage::onLkeImageBtnClicked()
{
    // 检测用户是否登录，登录时才能点赞
    Login* login = new Login();
    Toast::showMessage("先登录，登录完成之后才能点赞", login);
}

void PlayerPage::moveWindows(const QPoint &point)
{
    // point已经是基于屏幕的全局坐标
    QPoint newPoint = point + QPoint(this->width() - volume->width() - 13, 533);
    volume->move(newPoint);

    newPoint = point + QPoint(this->width() - playSpeed->width() - 72, 563);
    playSpeed->move(newPoint);
}
