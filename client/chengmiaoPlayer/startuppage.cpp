#include "startuppage.h"
#include "./model/datacenter.h"
#include "util.h"
#include "toast.h"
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

    // 临时用户登录成功信号槽
    auto dataCenter = model::DataCenter::getInstance();
    connect(dataCenter, &model::DataCenter::loginTempUserDone, this, [=] {
        loginSuccess = true;
        // 临时用户登录成功，则当前用户身份为临时用户
        // 临时用户在服务器上没有个人信息，因此从服务器上无法获取到临时用户个人信息
        // 此处为当前的临时用户设置一个userInfo结构，后续首页、我的页面中需要区分出临时用户
        dataCenter->buildTempUserInfo();
        // 构建临时用户信息成功
        mySelfInfoSuccess = true;
    });

    // session登录成功
    connect(dataCenter, &model::DataCenter::loginSessionDone, this, [=](bool isTempUser) {
        loginSuccess = true;
        if (isTempUser)
        {
            dataCenter->buildTempUserInfo();
            mySelfInfoSuccess = true;
        }
        else
        {
            dataCenter->getMyselfInfoAsync();
        }
    });

    // session登录失败
    connect(dataCenter, &model::DataCenter::loginSessionFailed, this, [=](const QString& reason) {
        loginSuccess = false;
        Toast::showMessage("session登录失败, " + reason);
    });

    // 获取个人信息完成
    connect(dataCenter, &model::DataCenter::getMyselfInfoDone, this, [=] {
        mySelfInfoSuccess = true;
    });
}

void StartupPage::startTimer()
{
    QTimer* timer = new QTimer();
    // 如果定时器不是单次触发(singleShot为false)，
    // 那么会在间隔时间到达时重复触发timeout信号
    connect(timer, &QTimer::timeout, this, [=] {
        // 临时用户登录成功，删除定时器，关闭该页面
        if (loginSuccess)
        {
            timer->stop();
            delete timer;
            close();
        }
    });

    timer->start(2000);

    // 如果sessionId为空，说明用户是第一次使用chengmiaoPlayer，此时以临时用户方式登录
    // 如果sessionId非空，但是当前用户是临时用户，此时以临时用户方式登录
    // 如果sessionId非空，当前用户也是非临时用户，此时使用session登录
    auto dataCenter = model::DataCenter::getInstance();
    QString sessionId = dataCenter->getLoginSessionId();
    if (sessionId.isEmpty() || dataCenter->getMyselfInfo()->isTempUser())
    {
        // 临时登录
        dataCenter->loginTempUserAsync();
    }
    else
    {
        dataCenter->loginSessionAsync();
    }
}