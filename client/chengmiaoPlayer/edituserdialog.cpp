#include "edituserdialog.h"
#include "ui_edituserdialog.h"
#include "chengmiaoplayer.h"
#include "./model/datacenter.h"
#include "toast.h"

EditUserDialog::EditUserDialog(QWidget *parent, const QString& text, model::AdminInfo& adminInfo)
    : QDialog(parent)
    , ui(new Ui::EditUserDialog)
    , adminInfo(adminInfo)
{
    ui->setupUi(this);
    // 去除窗口边框
    setWindowFlag(Qt::FramelessWindowHint);
    // 设置窗口透明
    setAttribute(Qt::WA_TranslucentBackground);
    // 设置窗口描述
    ui->titleLabel->setText(text);

    // 取消按钮点击
    connect(ui->cancelBtn, &QPushButton::clicked, this, &EditUserDialog::onCancelBtnClicked);
    // 将窗口位置移动到和主窗口左上角重合
    chengmiaoPlayer* chengmiaoPlayer = chengmiaoPlayer::getInstance();
    this->move(chengmiaoPlayer->mapToGlobal(QPoint(0, 0)));

    // 对emailEdit中的邮箱进行校验
    QRegularExpression regExp(R"([a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\.[a-zA-Z]{2,}$)");
    QValidator* validator = new QRegularExpressionValidator(regExp, this);
    ui->emailEdit->setValidator(validator);

    // 设置用户角色
    ui->roleComboBox->addItem("平台管理员");
    ui->roleComboBox->setCurrentIndex(0);
    ui->nameEdit->setMaxLength(16);

    // 设置管理员信息
    if (!adminInfo.userId.isEmpty())
    {
        // 编辑管理员信息
        ui->emailEdit->setText(adminInfo.email);
        // 目前角色只有一个
        if (model::RoleType::Admin == adminInfo.roleType)
        {
            ui->roleComboBox->setCurrentIndex(0);
        }
        ui->nameEdit->setText(adminInfo.nickname);
        if (model::enable == adminInfo.userStatus)
        {
            ui->startRadioBtn->setChecked(true);
        }
        else
        {
            ui->stopRadioBtn->setChecked(true);
        }
        ui->commentTextEdit->setPlainText(adminInfo.userMemo);
    }

    // 编辑框内容变化信号
    connect(ui->commentTextEdit, &QPlainTextEdit::textChanged, this, [=]{
        QString text = ui->commentTextEdit->toPlainText();
        int wordCount = text.size();
        if (wordCount <= 10)
        {
            ui->wordCount->setText(QString::number(wordCount) + "/10");
        }
        else
        {
            ui->commentTextEdit->setPlainText(text.mid(0, 10));
        }
    });

    // 取消按钮点击
    connect(ui->submitBtn, &QPushButton::clicked, this, &EditUserDialog::onSubmitBtnClicked);
    connect(ui->cancelBtn, &QPushButton::clicked, this, &EditUserDialog::onCancelBtnClicked);
}

EditUserDialog::~EditUserDialog()
{
    delete ui;
}

bool EditUserDialog::getCommitResult() const
{
    return isCommit;
}

void EditUserDialog::setEmailEditReadOnly(bool isReadOnly)
{
    ui->emailEdit->setReadOnly(isReadOnly);
}

void EditUserDialog::onSubmitBtnClicked()
{
    // 校验邮箱格式是否正确
    if (!ui->emailEdit->hasAcceptableInput())
    {
        Toast::showMessage("管理员邮箱格式错误!!!");
        return;
    }

    // 当用户点击提交时，将新增或编辑的管理员信息收集 adminInfo
    adminInfo.email = ui->emailEdit->text();
    // 角色
    adminInfo.roleType = model::RoleType::Admin;
    // 昵称
    adminInfo.nickname = ui->nameEdit->text();
    // 状态
    model::AdminStatus adminStatus = model::AdminStatus::enable;
    if (ui->stopRadioBtn->isChecked())
    {
        adminStatus = model::AdminStatus::disable;
    }

    // 注意：禁止管理员自己修改自己
    auto dataCenter = model::DataCenter::getInstance();
    auto myselfInfo = dataCenter->getMyselfInfo();
    if (myselfInfo->userId == adminInfo.userId && adminStatus != adminInfo.userStatus)
    {
        Toast::showMessage("禁止管理员启用或禁用自己");
        return;
    }

    adminInfo.userStatus = adminStatus;
    adminInfo.userMemo = ui->commentTextEdit->toPlainText();
    isCommit = true;
    close();
}

void EditUserDialog::onCancelBtnClicked()
{
    isCommit = false;
    close();
}