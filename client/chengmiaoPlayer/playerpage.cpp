#include "playerpage.h"
#include "ui_playerpage.h"
#include "login.h"
#include "toast.h"
#include <QMouseEvent>
#include <QShortcut>
#include <QShowEvent>
#include <QHideEvent>
#include <QMoveEvent>
#include <QResizeEvent>

PlayerPage::PlayerPage(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::PlayerPage)
{
    ui->setupUi(this);

    setWindowFlag(Qt::FramelessWindowHint);
    setAttribute(Qt::WA_ShowModal);

    volume = new Volume(this);
    playSpeed = new PlaySpeed(this);

    // 弹幕区域布局
    initBarrageArea();

    mpvPlayer = new MpvPlayer(ui->screen);

    // 播放按钮绑定空格快捷键
    QShortcut* shortcut = new QShortcut(ui->playBtn);
    QKeySequence keySequence(" ");
    shortcut->setKey(keySequence);
    connect(shortcut, &QShortcut::activated, this, [=](){
        ui->playBtn->animateClick();
    });

    connect(ui->minBtn, &QPushButton::clicked, this, &QWidget::showMinimized);
    connect(ui->quitBtn, &QPushButton::clicked, this, &QWidget::close);
    connect(ui->volumeBtn, &QPushButton::clicked, this, &PlayerPage::onVolumeBtnClicked);
    connect(ui->speedBtn, &QPushButton::clicked, this, &PlayerPage::onSpeedBtnClicked);
    connect(ui->likeImageBtn, &QPushButton::clicked, this, &PlayerPage::onLkeImageBtnClicked);
    connect(ui->playBtn, &QPushButton::clicked, this, &PlayerPage::onplayBtnClicked);
    connect(playSpeed, &PlaySpeed::setPlaySpeed, this, &PlayerPage::onplaySpeedChanged);
    connect(volume, &Volume::setVolume, this, &PlayerPage::onsetVolume);
    connect(ui->videoSlider, &PlaySlider::setPlayProgress, this, &PlayerPage::onsetPlayProgress);
    connect(ui->bulletScreenBtn, &QPushButton::clicked, this, &PlayerPage::onBulletScreenClicked); // 开启弹幕
    connect(ui->bulletScreenText, &BarrageEdit::sendBulletScreen, this, &PlayerPage::onsendBulletScreenBtnClicked); // 发送弹幕
}

PlayerPage::~PlayerPage()
{
    delete ui;
}

void PlayerPage::showEvent(QShowEvent *event)
{
    QWidget::showEvent(event);
    if (barrageArea && !isMinimized())
    {
        updateBarrageAreaGeometry();
        barrageArea->show();
        barrageArea->raise();
    }
}

void PlayerPage::hideEvent(QHideEvent *event)
{
    if (barrageArea)
    {
        barrageArea->hide();
    }
    QWidget::hideEvent(event);
}

void PlayerPage::moveEvent(QMoveEvent *event)
{
    QWidget::moveEvent(event);
    updateBarrageAreaGeometry();
}

void PlayerPage::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);
    updateBarrageAreaGeometry();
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

            // 移动弹幕窗口到播放器的head之后
            QPoint point = geometry().topLeft();
            point.setY(point.ry() + 60);
            barrageArea->move(point);
            return;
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

void PlayerPage::onplayBtnClicked()
{
    isPlay = !isPlay;
    if (isPlay)
    {
        // 播放
        ui->playBtn->setStyleSheet("border-image: url(:/images/PlayPage/bofang.png)");
        mpvPlayer->play();
    }
    else
    {
        // 暂停
        ui->playBtn->setStyleSheet("border-image: url(:/images/PlayPage/zanting.png)");
        mpvPlayer->pause();
    }
    // 播放完毕，再⼀次点击播放按钮时，重新开始播放
    if (playTime == 10 && isPlay)
    {
        // 播放位置修改到起始为止，用户点击播放按钮可以重新播放
        this->playTime = 0;
        startPlaying(videoFilePath);
        mpvPlayer->play();
    }
}

void PlayerPage::onplaySpeedChanged(double speed)
{
    mpvPlayer->setPlaySpeed(speed);
}

void PlayerPage::onsetVolume(int volumeRatio)
{
    mpvPlayer->setVolume(volumeRatio);
}

QString PlayerPage::secondToTime(int64_t second)
{
    QString time;
    // 小时存在时才显示
    if (second/60/60)
    {
        time += QString::asprintf("%02lld", second/60/60);
    }
    // 拼接上分和秒
    time += QString::asprintf("%02lld:%02lld", second/60, second%60);
    return time;
}

void PlayerPage::initBarrageArea()
{
    // 创建弹幕的显示区域对话框，该对话框没有边框，背景透明
    barrageArea = new QDialog(this);
    barrageArea->setWindowFlags(Qt::FramelessWindowHint | Qt::Dialog);
    barrageArea->setAttribute(Qt::WA_TranslucentBackground);
    barrageArea->setAttribute(Qt::WA_ShowWithoutActivating);
    barrageArea->setMinimumSize(this->width(), 38 * 3);

    // 垂直布局器，添加到对话框中
    QVBoxLayout* layout = new QVBoxLayout(barrageArea);
    barrageArea->setLayout(layout);

    // 在弹幕区域添加用来显示三行弹幕的控件
    top = new QFrame(this);
    top->setFixedSize(this->width(), 38);

    middle = new QFrame(this);
    middle->setFixedSize(this->width(), 38);

    bottom = new QFrame(this);
    bottom->setFixedSize(this->width(), 38);

    layout->addWidget(top);
    layout->addWidget(middle);
    layout->addWidget(bottom);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);

    // 在播放窗口显示后定位和显示弹幕，构造时还没有最终窗口位置
}

void PlayerPage::updateBarrageAreaGeometry()
{
    if (!barrageArea || !top || !middle || !bottom)
    {
        return;
    }

    const int videoWidth = ui->screen->width();
    top->setFixedWidth(videoWidth);
    middle->setFixedWidth(videoWidth);
    bottom->setFixedWidth(videoWidth);
    barrageArea->setFixedSize(videoWidth, 38 * 3);
    barrageArea->move(ui->screen->mapToGlobal(QPoint(0, 0)));
}

void PlayerPage::showBulletScreen()
{
    // 如果打开关闭时，则不需要添加弹幕到界面
    if (!isStartBS)
    {
        return;
    }

    // 1. 获取当前playTime点的所有屏幕
    QList<BulletScreenInfo> bulletScreenList = bulletScreenLists.value(playTime);
    BulletScreenItem* bsItem = nullptr;
    // 2. 将弹幕显示出来
    int xTop, xMiddle, xBottom;
    xTop = xMiddle = xBottom = top->width();
    for (int i = 0; i < bulletScreenList.size(); i++)
    {
        BulletScreenInfo& bsInfo = bulletScreenList[i];
        if (i % 3 == 0)
        {
            // 弹幕显示在第一行
            bsItem = new BulletScreenItem(top);
            bsItem->setBulletScreenText(bsInfo.text);

            // 给弹幕设置动画属性
            int duration = 10000 * xTop / (double)(top->width() + 30 * 18);
            bsItem->setBulletScreenAnimal(xTop, duration);
            xTop += bsItem->width() + 4 * 18; // // 同一行间隔4个汉字，因为字体大小为18px，因此4*18，就是4个汉字的宽度
        }
        else if (i % 3 == 1)
        {
            // 弹幕显示在第二行
            bsItem = new BulletScreenItem(middle);
            bsItem->setBulletScreenText(bsInfo.text);

            // 给弹幕设置动画属性
            int duration = 10000 * xMiddle / (double)(middle->width() + 30 * 18);
            bsItem->setBulletScreenAnimal(xMiddle + 18, duration);
            xMiddle += bsItem->width() + 4 * 18; // // 同一行间隔4个汉字，因为字体大小为18px，因此4*18，就是4个汉字的宽度
        }
        else
        {
            // 弹幕显示在第三行
            bsItem = new BulletScreenItem(bottom);
            bsItem->setBulletScreenText(bsInfo.text);

            // 给弹幕设置动画属性
            int duration = 10000 * xBottom / (double)(bottom->width() + 30 * 18);
            bsItem->setBulletScreenAnimal(xBottom + 2 * 18, duration);
            xBottom += bsItem->width() + 4 * 18; // // 同一行间隔4个汉字，因为字体大小为18px，因此4*18，就是4个汉字的宽度
        }
        bsItem->startAnimal();

    }
}

void PlayerPage::onPlayPositionChanged(int64_t playtime)
{
    this->playTime = playtime;
    QString curPlayTime = secondToTime(this->playTime);
    QString totalTime = secondToTime(10);
    ui->duration->setText(curPlayTime + "/" + totalTime);

    // 修改进度条
    ui->videoSlider->setPlayStep((double)this->playTime/10);

    // 当播放结束时，设置播放按钮为暂停状态
    if (this->playTime == 10)
    {
        // 视频播放完毕，更新播放按钮图标
        // 此时播放按钮应该变为暂停
        isPlay = false;
        ui->playBtn->setStyleSheet("border-image: url(:/images/PlayPage/zanting.png)");
    }

    // 随着视频播放持续，要实时更新弹幕数据
    showBulletScreen();
}

void PlayerPage::onsetPlayProgress(double playRatio)
{
    // 更新播放时间
    playTime = 10 * playRatio;
    mpvPlayer->setCurrentPlayPosition(playTime);
}

void PlayerPage::onBulletScreenClicked()
{
    isStartBS = !isStartBS;
    if (isStartBS)
    {
        ui->bulletScreenBtn->setStyleSheet("border-image:url(:/images/PlayPage/danmu.png)");
        // 打开弹幕
        barrageArea->show();
    }
    else
    {
        ui->bulletScreenBtn->setStyleSheet("border-image:url(:/images/PlayPage/danmuguan.png)");
        // 关闭弹幕
        barrageArea->hide();
    }
}

void PlayerPage::onsendBulletScreenBtnClicked(const QString &text)
{
    // 如果弹幕是关闭的则无法发送弹幕
    if (!isStartBS)
    {
        Toast::showMessage("请打开弹幕开关...");
        return;
    }
    BulletScreenItem* bs = new BulletScreenItem(top);
    QPixmap pixmap(":/images/homePage/touxiang.png");
    bs->setBulletScreenIcon(pixmap);
    bs->setBulletScreenText(text);
    int duration = 10000 * width() / (double)(30 * 18 + 1450);
    bs->setBulletScreenAnimal(top->width(), duration);
    bs->startAnimal();
}

void PlayerPage::moveWindows(const QPoint &point)
{
    // point已经是基于屏幕的全局坐标
    QPoint newPoint = point + QPoint(this->width() - volume->width() - 13, 533);
    volume->move(newPoint);

    newPoint = point + QPoint(this->width() - playSpeed->width() - 72, 563);
    playSpeed->move(newPoint);
}

void PlayerPage::startPlaying(const QString &videoFilePath)
{
    // 因为视频关闭之后，实际mpv对象就被mpv库销毁了
    // 所以每次播放视频前，需要重新创建mpv对象
    connect(mpvPlayer, &MpvPlayer::playPositionChanged,
            this, &PlayerPage::onPlayPositionChanged);
    mpvPlayer->startPlay(videoFilePath);

    // 视频加载成功后会立马播放，初始先设置为暂停，让用户点击播放按钮去播放
    mpvPlayer->pause();

    // 保存当前播放视频路径，播放结束时点击再次播放时需要⽤到
    this->videoFilePath = videoFilePath;

    // 加载弹幕数据
    buildBulletScreenData();
}

void PlayerPage::buildBulletScreenData()
{
    QList<BulletScreenInfo> bulletScreenList;
    // 构造弹幕数据-不同时间点弹幕，1 2 3秒钟，每秒一条弹幕
    for (int i = 0; i < 3; i++)
    {
        BulletScreenInfo bsItem("1000001", i + 1, "我是弹幕" + QString::number(i));
        bulletScreenList.append(bsItem);
        bulletScreenLists.insert(bsItem.playTime, bulletScreenList);
        bulletScreenList.clear();
    }
    // 构造弹幕数据-相同时间点弹幕
    for (int i = 0; i < 4; i++)
    {
        BulletScreenInfo bsItem("1000001", 5, "我是弹幕" + QString::number(4 + i));
        bulletScreenList.append(bsItem);
    }
    bulletScreenLists.insert(bulletScreenList[0].playTime, bulletScreenList);
}
