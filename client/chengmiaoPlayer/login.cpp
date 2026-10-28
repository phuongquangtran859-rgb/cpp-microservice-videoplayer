#include "login.h"
#include "util.h"
#include "ui_login.h"
#include "toast.h"
#include "chengmiaoplayer.h"
#include "./model/datacenter.h"
#include <QGraphicsDropShadowEffect>
#include <QRegularExpressionValidator>

Login::Login(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Login)
{
    ui->setupUi(this);

    // 去除窗口边框，并设置窗口为模态对话框
    setWindowFlags(Qt::FramelessWindowHint | Qt::Dialog);
    setAttribute(Qt::WA_ShowModal, true);

    // lineEdit限制
    ui->passwordNum->setEchoMode(QLineEdit::Password);

    // 手机编辑框和账号限制
    QRegularExpression regExp("^1\\d{10}$");
    QValidator* validator = new QRegularExpressionValidator(regExp, this);
    ui->accountNum->setValidator(validator);
    ui->phoneNum->setValidator(validator);

    // 创建整数验证器，输入为0~999999
    QIntValidator* intValid = new QIntValidator(0, 999999, ui->authcode);
    ui->authcode->setValidator(intValid);
    ui->authcode->setMaxLength(6);

    // 窗口加上阴影效果
    setAttribute(Qt::WA_TranslucentBackground); // 阴影效果必须要窗口透明
    QGraphicsDropShadowEffect* shadowEffect = new QGraphicsDropShadowEffect(this);
    shadowEffect->setColor(Qt::black);
    shadowEffect->setBlurRadius(5);
    shadowEffect->setOffset(0);
    ui->loginBg->setGraphicsEffect(shadowEffect);

    // 密码登录和短信登录，假设默认为密码登录
    ui->messageWidget->show();
    ui->passwordWidget->hide();

    // 最小化和关闭按钮槽函数
    connect(ui->min, &QPushButton::clicked, this, &QWidget::showMinimized);
    connect(ui->quit, &QPushButton::clicked, this, &QWidget::close);
    connect(ui->passwordBtn, &QPushButton::clicked, this, &Login::onPasswordBtnClicked);
    connect(ui->messageBtn, &QPushButton::clicked, this, &Login::onMessageBtnClicked);
    connect(ui->authcodeBtn, &QPushButton::clicked, this, &Login::onAuthcodeBtnClicked);
    connect(ui->loginOrRegister, &QPushButton::clicked, this, &Login::onLoginAndRegisterBtnClicked);
    connect(ui->registerNow, &QPushButton::clicked, this, &Login::onRegisterBtnClicked);
    connect(ui->loginNow, &QPushButton::clicked, this, &Login::onLoginNowBtnClicked);

    // 获取邮箱验证码成功
    auto dataCenter = model::DataCenter::getInstance();
    connect(dataCenter, &model::DataCenter::getAuthcodeDone, this, [=](const QString& authcodeId) {
        this->authcodeId = authcodeId;
        LOG() << "获取短信验证码!!!";
    });

    // 短信登录成功
    connect(dataCenter, &model::DataCenter::loginWithMessageDone, this, [=]() {
        emit loginSuccess(); // 由MySelfWidget来处理，从新获取登录成功的用户的个人信息 以及 视频列表
        close();
    });

    // 短信登录失败
    connect(dataCenter, &model::DataCenter::loginWithMessageFailed, this, [=](const QString& errorInfo) {
        Toast::showMessage(errorInfo);
    });

    // 密码登录成功
    connect(dataCenter, &model::DataCenter::loginWithPasswordDone, this, [=]() {
        emit loginSuccess(); // 由MySelfWidget来处理，从新获取登录成功的用户的个人信息以及视频列表
        close();
    });

    // 密码登录失败
    connect(dataCenter, &model::DataCenter::loginWithMessageFailed, this, [=](const QString& errorInfo) {
        Toast::showMessage(errorInfo);
    });
}

Login::~Login()
{
    delete ui;
}

void Login::reset()
{
    ui->accountNum->setText("");
    ui->passwordNum->setText("");
    ui->phoneNum->setText("");
    ui->authcode->setText("");
}

void Login::onPasswordBtnClicked()
{
    ui->messageWidget->hide();
    ui->passwordWidget->show();
    ui->passwordBtn->setStyleSheet("QPushButton {"
                                   "color: #3ECEFE;"
                                   "font-weight: bold;"
                                   "border: none;"
                                   "border-bottom: 6px solid #3ECEFE;}");
    ui->messageBtn->setStyleSheet("QPushButton {"
                                  "color: #222222;"
                                  "border: none;"
                                  "border-bottom: 2px solid #B5ECFF;}");
}

void Login::onMessageBtnClicked()
{
    ui->messageBtn->setStyleSheet("QPushButton {"
                                   "color: #3ECEFE;"
                                   "font-weight: bold;"
                                   "border: none;"
                                   "border-bottom: 6px solid #3ECEFE;}");
    ui->passwordBtn->setStyleSheet("QPushButton {"
                                  "color: #222222;"
                                  "border: none;"
                                  "border-bottom: 2px solid #B5ECFF;}");
    ui->messageWidget->show();
    ui->passwordWidget->hide();
}

// 获取验证码
void Login::onAuthcodeBtnClicked()
{
    const QString& phoneNum = ui->phoneNum->text();
    if (phoneNum.isEmpty())
    {
        Toast::showMessage("手机号不能为空");
    }
    else
    {
        auto dataCenter = model::DataCenter::getInstance();
        dataCenter->getAuthcodeAsync(ui->phoneNum->text());
    }
}

void Login::onLoginAndRegisterBtnClicked()
{
    // 检测邮箱 或 验证码是否输入
    const QString& phoneNum = ui->phoneNum->text();
    const QString& authcode = ui->authcode->text();
    if (phoneNum.isEmpty() || authcode.isEmpty())
    {
        Toast::showMessage("手机号或验证码不能为空");
        return;
    }

    // 手机号注册
    auto dataCenter = model::DataCenter::getInstance();
    dataCenter->loginWithMessageAsync(phoneNum, authcode, authcodeId);
}

void Login::onRegisterBtnClicked()
{
    // 切换 立即注册 和 立即登录 按钮的样式
    ui->registerNow->setStyleSheet("#registerNow {"
                                   "background-color: #3ECEFE;"
                                   "color: #FFFFFF;"
                                   "border-radius: 36px;"
                                   "}");
    ui->loginNow->setStyleSheet("#loginNow {"
                                "background-color: #FFFFFF;"
                                "color: #222222;"
                                "border-radius: 36px;"
                                "border: 1px solid #C3C9D9;"
                                "}");
    // 切换到短信登录页面
    onMessageBtnClicked();
}

void Login::onLoginNowBtnClicked()
{
    // 切换 立即注册 和 立即登录 按钮的样式
    ui->loginNow->setStyleSheet("#loginNow {"
                                "background-color: #3ECEFE;"
                                "color: #FFFFFF;"
                                "border-radius: 36px;"
                                "}");
    ui->registerNow->setStyleSheet("#registerNow {"
                                   "background-color: #FFFFFF;"
                                   "color: #222222;"
                                   "border-radius: 36px;"
                                   "border: 1px solid #C2C9D9;"
                                   "}");
    // 获取邮箱或用户昵称 和 密码
    QString accountNum = ui->accountNum->text();
    QString password = ui->passwordNum->text();
    // 发送密码登录请求
    auto dataCenter = model::DataCenter::getInstance();
    dataCenter->loginWithPasswordAsync(accountNum, password);
}

