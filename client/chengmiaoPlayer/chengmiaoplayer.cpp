#include "chengmiaoplayer.h"
#include "ui_chengmiaoplayer.h"
#include <QGraphicsDropShadowEffect>
#include <QMouseEvent>
#include "util.h"

chengmiaoPlayer::chengmiaoPlayer(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::chengmiaoPlayer)
{
    ui->setupUi(this);
    initUI();
    connectSignalAndSlot();
}

chengmiaoPlayer::~chengmiaoPlayer()
{
    delete ui;
}

// 初始化实例指针, 并获取实例
chengmiaoPlayer* chengmiaoPlayer::instance = nullptr;
chengmiaoPlayer *chengmiaoPlayer::getInstance()
{
    if (instance == nullptr)
    {
        instance = new chengmiaoPlayer();
    }
    return instance;
}

void chengmiaoPlayer::onSwitchPage(int pageId)
{
    ui->stackedWidget->setCurrentIndex(pageId);
    resetswitchBtnInfo(pageId);
}

void chengmiaoPlayer::initUI()
{
    // 去除窗口的边框
    setWindowFlag(Qt::FramelessWindowHint);
    setAttribute(Qt::WA_TranslucentBackground);

    // 设置窗口图标
    setWindowIcon(QIcon(":/images/homePage/logo.png"));

    // 窗口添加阴影效果
    QGraphicsDropShadowEffect* dropShadow = new QGraphicsDropShadowEffect(this);
    dropShadow->setColor(Qt::black);
    dropShadow->setBlurRadius(5);
    dropShadow->setOffset(0, 0);
    ui->CMPlayerBg->setGraphicsEffect(dropShadow);

    // 设置页面切换按钮的文本和图片
    ui->homePageBtn->setTextColor("#000000");
    ui->homePageBtn->setImageAndText(":/images/homePage/shouyexuan.png", "首页", HomePage);
    ui->myPageBtn->setTextColor("#999999");
    ui->myPageBtn->setImageAndText(":/images/homePage/wode.png", "我的", MyselfPage);
    ui->sysPageBtn->setTextColor("#999999");
    ui->sysPageBtn->setImageAndText(":/images/homePage/admin.png", "系统", AdminPage);
}

void chengmiaoPlayer::connectSignalAndSlot()
{
    connect(ui->minBtn, &QPushButton::clicked, this, &QWidget::showMinimized);
    connect(ui->quitBtn, &QPushButton::clicked, this, &QWidget::close);

    connect(ui->homePageBtn, &PageSwitchButton::switchPage, this, &chengmiaoPlayer::onSwitchPage);
    connect(ui->myPageBtn, &PageSwitchButton::switchPage, this, &chengmiaoPlayer::onSwitchPage);
    connect(ui->sysPageBtn, &PageSwitchButton::switchPage, this, &chengmiaoPlayer::onSwitchPage);
    connect(ui->myPage, &MyselfWidget::switchUploadVideoPage, this, [=](int pageId){
        LOG() << "由我的页面切换到上传视频页面";
        onSwitchPage(pageId);
    });
    connect(ui->uploadVideoPage, &UploadVideoPage::switchMyselfPage, this, [=](int pageId){
        onSwitchPage(pageId);
    });
}

void chengmiaoPlayer::resetswitchBtnInfo(int pageId)
{
    // 重新设置bodyLeft中按钮上的文本和图片的高亮
    // 设置文本的颜色
    QList<PageSwitchButton*> switchBtns = findChildren<PageSwitchButton*>();
    for (auto switchBtn : switchBtns)
    {
        if (switchBtn->getPageId() != pageId)
        {
            switchBtn->setTextColor("#999999");
        }
    }

    // 设置按钮的图片
    if (pageId == HomePage)
    {
        // 在HomePageBtn的图片设置为高亮
        // 将MyselfPageBtn、AdminPageBtn的图片设置为灰色
        ui->homePageBtn->setImage(":/images/homePage/shouyexuan.png");
        ui->myPageBtn->setImage(":/images/homePage/wode.png");
        ui->sysPageBtn->setImage(":/images/homePage/admin.png");
    }
    else if (pageId == MyselfPage)
    {
        ui->homePageBtn->setImage(":/images/homePage/shouye.png");
        ui->myPageBtn->setImage(":/images/homePage/wodexuan.png");
        ui->sysPageBtn->setImage(":/images/homePage/admin.png");
    }
    else if (pageId == AdminPage)
    {
        ui->homePageBtn->setImage(":/images/homePage/shouye.png");
        ui->myPageBtn->setImage(":/images/homePage/wode.png");
        ui->sysPageBtn->setImage(":/images/homePage/adminxuan.png");
    }
    else
    {
        LOG() << "暂不支持的页面";
    }
}

void chengmiaoPlayer::mousePressEvent(QMouseEvent *event)
{
    // 先要获取鼠标点击时的位置
    QPoint point = event->position().toPoint();
    // 检测该位置是否在 head 中且是鼠标左键单击时
    if (ui->head->geometry().contains(point))
    {
        if (event->buttons() == Qt::LeftButton)
        {
            dragPos = event->globalPosition().toPoint() - geometry().topLeft();
            return;
        }
    }
    QWidget::mousePressEvent(event);
}

void chengmiaoPlayer::mouseMoveEvent(QMouseEvent *event)
{
    QPoint point = event->position().toPoint();
    if (ui->head->geometry().contains(point))
    {
        if (event->buttons() == Qt::LeftButton)
        {
            move(event->globalPosition().toPoint() - dragPos);
            return;
        }
    }
}


