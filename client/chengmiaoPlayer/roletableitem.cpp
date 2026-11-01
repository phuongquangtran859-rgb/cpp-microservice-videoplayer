#include "roletableitem.h"
#include "ui_roletableitem.h"
#include "edituserdialog.h"
#include "./model/datacenter.h"
#include "toast.h"

RoleTableItem::RoleTableItem(QWidget *parent, const model::AdminInfo& adminInfo, int seqNumber)
    : QWidget(parent)
    , ui(new Ui::RoleTableItem)
    , adminInfo(adminInfo)
{
    ui->setupUi(this);

    // 初始化样式表
    initStyleSheet();

    // 更新界面UI
    updateUI(seqNumber);

    // 编辑按钮点击
    connect(ui->editBtn, &QPushButton::clicked, this, &RoleTableItem::onEditBtnClicked);
    // 状态按钮点击
    connect(ui->statusButton, &QPushButton::clicked, this, &RoleTableItem::onStatusBtnClicked);
    // 删除管理员成功
    connect(ui->delBtn, &QPushButton::clicked, this,  &RoleTableItem::onDeleteBtnClicked);

    auto dataCenter = model::DataCenter::getInstance();
    connect(dataCenter, &model::DataCenter::editAdminDone, this, [=](const QString& adminId) {
        ui->phoneLabel->setText(this->adminInfo.phone);
        ui->nameLabel->setText(this->adminInfo.nickname);
        // 状态
        if (model::enable == this->adminInfo.userStatus)
        {
            // 启用
            ui->statusButton->setText("启用");
        }
        else if (model::disable == this->adminInfo.userStatus)
        {
            // 禁用
            ui->statusButton->setText("禁用");
        }
        // 修改状态按钮的样式
        ui->statusButton->setStyleSheet(styleSheet[ui->statusButton->text()]);
        ui->commentLabel->setText(this->adminInfo.userMemo);
    });
}

RoleTableItem::~RoleTableItem()
{
    delete ui;
}

void RoleTableItem::updateUI(int seqNumber)
{
    // 序号
    ui->idLabel->setText(QString::number(seqNumber));
    // 用户角色
    if (model::Admin == adminInfo.roleType)
    {
        // 普通管理员
        ui->roleLabel->setText("平台管理员");
    }
    else if (model::SuperAdmin == adminInfo.roleType)
    {
        // 超级管理员：没有编辑和删除的操作，只显示一个按钮，状态按钮的点击操作禁用
        ui->roleLabel->setText("超级管理员");
        ui->delBtn->hide();
        ui->editBtn->setText("--");
        ui->editBtn->move(1145, 25);
        ui->editBtn->setEnabled(false);
        ui->editBtn->setStyleSheet(styleSheet["--"]);
    }

    // 手机号
    ui->phoneLabel->setText(adminInfo.phone);
    // 用户昵称
    ui->nameLabel->setText(adminInfo.nickname);
    // 状态
    if (model::enable == adminInfo.userStatus)
    {
        // 启用
        ui->statusButton->setText("启用");
    }
    else if (model::disable == adminInfo.userStatus)
    {
        // 禁用
        ui->statusButton->setText("禁用");
    }

    // 修改状态按钮的样式
    ui->statusButton->setStyleSheet(styleSheet[ui->statusButton->text()]);
    // 备注
    ui->commentLabel->setText(adminInfo.userMemo);
    ui->statusButton->setEnabled(adminInfo.roleType != model::SuperAdmin);
}

void RoleTableItem::initStyleSheet()
{
    styleSheet.insert("启用", "#statusButton{"
                              "border : none;"
                              "background-color : #EBF3FF;"
                              "border-radius : 10px;"
                              "border : 1px solid #EBEDF0;"
                              "font-size : 12px;"
                              "color : #3686FF;"
                              "}");

    styleSheet.insert("禁用", "#statusButton{"
                              "border : none;"
                              "background-color : #FFF0F0;"
                              "border-radius : 10px;"
                              "border : 1px solid #EBEDF0;"
                              "font-size : 12px;"
                              "color : #FD6A6A;"
                              "}");

    styleSheet.insert("--", "#editBtn{"
                            "border : none;"
                            "background-color : #FFFFFF;"
                            "border-radius : 10px;"
                            "font-size : 12px;"
                            "color : #222222;"
                            "}");
}

bool RoleTableItem::logUserIsAdminSelf(const QString &text)
{
    auto dataCenter = model::DataCenter::getInstance();
    auto myselfInfo = dataCenter->getMyselfInfo();
    if (myselfInfo->userId == adminInfo.userId)
    {
        Toast::showMessage(text);
        return true;
    }
    return false;
}

void RoleTableItem::onEditBtnClicked()
{
    // 提取当前管理员信息
    // QString userRole = ui->roleLabel->text();
    // if (userRole == "超级管理员")
    // {
    //     adminInfo.roleType = model::SuperAdmin;
    // }
    // else if (userRole == "平台管理员")
    // {
    //     adminInfo.roleType = model::Admin;
    // }

    // adminInfo.phone = ui->phoneLabel->text();
    // adminInfo.nickname = ui->nameLabel->text();
    // if (ui->statusButton->text() == "启用")
    // {
    //     adminInfo.userStatus = model::disable;
    // }
    // else
    // {
    //     adminInfo.userStatus = model::enable;
    // }
    // adminInfo.userMemo = ui->commentLabel->text();

    EditUserDialog* editUserDlg = new EditUserDialog(nullptr, "编辑后台用户", adminInfo);
    editUserDlg->exec();
    // 如果用户点击了提交按钮，向服务器发送编辑用户请求
    if (editUserDlg->getCommitResult())
    {
        auto dataCenter = model::DataCenter::getInstance();
        dataCenter->editAdminAsync(adminInfo);
    }
    delete editUserDlg;
}

void RoleTableItem::onStatusBtnClicked()
{
    // 注意：管理员不能自己禁用或启用自己 也不能修改超级管理员的状态
    if (logUserIsAdminSelf("管理员不能自己启用或禁用自己"))
    {
        return;
    }

    // 平台管理员不能修改超级管理员的状态
    if (model::RoleType::SuperAdmin == adminInfo.roleType)
    {
        Toast::showMessage("不能启用或禁用超级管理员");
        return;
    }
    QString statusBtnText = ui->statusButton->text();
    if (statusBtnText == "启用")
    {
        adminInfo.userStatus = model::AdminStatus::disable;
        statusBtnText = "禁用";
    }
    else
    {
        adminInfo.userStatus = model::AdminStatus::enable;
        statusBtnText = "启用";
    }
    ui->statusButton->setText(statusBtnText);
    ui->statusButton->setStyleSheet(styleSheet[statusBtnText]);

    auto dataCenter = model::DataCenter::getInstance();
    auto adminListPtr = dataCenter->getAdminList();
    adminListPtr->setAdminStatus(adminInfo.userId, adminInfo.userStatus);

    // 修改管理员状态
    dataCenter->setAdminStatusAsync(adminInfo);
}

void RoleTableItem::onDeleteBtnClicked()
{
    // 要删除的管理员是否为当前登录用户自己：自己不能删除自己
    if (logUserIsAdminSelf("禁止自己删除自己"))
    {
        return;
    }
    if (model::RoleType::SuperAdmin == adminInfo.roleType)
    {
        Toast::showMessage("不能删除超级管理员");
        return;
    }
    // 给服务器发送删除管理员的请求
    auto dataCenter = model::DataCenter::getInstance();
    dataCenter->delAdminAsync(adminInfo.userId);
}

