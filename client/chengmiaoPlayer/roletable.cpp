#include "roletable.h"
#include "ui_roletable.h"
#include "util.h"
#include "roletableitem.h"
#include "edituserdialog.h"
#include "./model/datacenter.h"
#include "toast.h"

RoleTable::RoleTable(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::RoleTable)
{
    ui->setupUi(this);

    // 创建分页器并显示
    paginator = new Paginator(20, ui->PaginatorArea);
    paginator->move(-5, 15);
    paginator->show();

    ui->layout->setAlignment(Qt::AlignTop);

    initStyle();

    ui->userStatus->addItem("全部分类");
    ui->userStatus->addItem("启用");
    ui->userStatus->addItem("停用");
    ui->userStatus->setCurrentIndex(0);

    // 限制编辑框只能输入邮箱
    QRegularExpression regExp(R"([a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\.[a-zA-Z]{2,}$)");
    QValidator* validator = new QRegularExpressionValidator(regExp, this);
    ui->email->setValidator(validator);

    connect(ui->resetBtn, &QPushButton::clicked, this, &RoleTable::onResetBtnClicked);
    connect(ui->queryBtn, &QPushButton::clicked, this, &RoleTable::onQueryBtnClicked);
    connect(ui->insertBtn, &QPushButton::clicked, this, &RoleTable::onInsertBtnClicked);

    // 获取管理员信息-通过邮箱
    auto dataCenter = model::DataCenter::getInstance();
    connect(dataCenter, &model::DataCenter::getAdminInfoByEmailDone, this, &RoleTable::updateRoleTable);

    // 获取管理员信息--通过状态
    connect(dataCenter, &model::DataCenter::getAdminInfoByStatusDone, this, &RoleTable::updateRoleTable);

    // 新增管理员
    connect(dataCenter, &model::DataCenter::newAdminDone, this, [=] {
        // 新增管理员成功，重新获取下管理员列表
        getAdminList(1);
    });

    // 删除管理员成功
    connect(dataCenter, &model::DataCenter::delAdminDone, this, [=] {
        getAdminList(1);
    });

    updateRoleTable();
}

RoleTable::~RoleTable()
{
    delete ui;
}

void RoleTable::initStyle()
{
    styleSheet.insert("选中", "background-color: #3ECEFF;"
                             "border-radius: 4px;"
                             "font-family: 微软雅黑;"
                             "font-size: 14px;"
                              "color: #FFFFFF;");
    styleSheet.insert("未选中", "background-color: #FFFFFF;"
                               "border-radius: 4px;"
                               "border: 1px solid #DCDEE0;"
                               "font-family: 微软雅黑;"
                               "font-size: 14px;"
                               "color: #222222;");
}

void RoleTable::onResetBtnClicked()
{
    // 让重置按钮高亮，查询按钮非高亮
    ui->resetBtn->setStyleSheet(styleSheet["选中"]);
    ui->queryBtn->setStyleSheet(styleSheet["未选中"]);
    ui->email->setText("");
    ui->userStatus->setCurrentText(0);

    // 获取管理员列表
    auto dataCenter = model::DataCenter::getInstance();
    auto myselfInfo = dataCenter->getMyselfInfo();
    if (myselfInfo->isAdminDisable())
    {
        Toast::showMessage("您已被禁止，无法进行操作!!!");
    }
    else
    {
        getAdminList(1);
    }
}

void RoleTable::onQueryBtnClicked()
{
    // 让重置按钮高亮，查询按钮非高亮
    ui->queryBtn->setStyleSheet(styleSheet["选中"]);
    ui->resetBtn->setStyleSheet(styleSheet["未选中"]);

    // 获取管理员列表
    auto dataCenter = model::DataCenter::getInstance();
    auto myselfInfo = dataCenter->getMyselfInfo();
    if (myselfInfo->isAdminDisable())
    {
        Toast::showMessage("您已被禁止，无法进行操作!!!");
    }
    else
    {
        LOG() << "查询按钮点击";
        adminStatus = static_cast<model::AdminStatus>(ui->userStatus->currentIndex());
        getAdminList(1);
    }
}

void RoleTable::updateRoleTable()
{
    // 1. 清空界面中旧的管理员信息
    QLayoutItem* item = nullptr;
    while ((item = ui->layout->takeAt(0)) != nullptr)
    {
        delete item->widget();
        delete item;
    }

    // 2. 获取管理员列表
    auto dataCenter = model::DataCenter::getInstance();
    auto adminListptr = dataCenter->getAdminList();
    if (adminListptr == nullptr)
    {
        return;
    }

    // 3. 重置分页器
    auto adminList = adminListptr->adminInfos;
    int adminCountPage = model::AdminList::PAGE_COUNT;
    int totalCount = adminListptr->totalCount;
    if (page == 1)
    {
        resetPaginator((totalCount + adminCountPage - 1) / adminCountPage);
    }

    // 4. 将管理员信息添加到界面中
    int seqNum = (page - 1) * adminCountPage + 1;
    for (int i = 0; i < adminList.size(); i++)
    {
        RoleTableItem* roleTableItem = new RoleTableItem(this, adminList[i], seqNum++);
        ui->layout->addWidget(roleTableItem);
    }
}

void RoleTable::getAdminList(int page)
{
    this->page = page;
    auto dataCenter = model::DataCenter::getInstance();
    // 将之前的管理员列表信息清空
    auto adminList = dataCenter->getAdminList();
    adminList->adminInfos.clear();

    // 如果邮箱不空，优先按照邮箱获取管理员信息，否则按照状态获取
    QString email = ui->email->text();
    if (!email.isEmpty())
    {
        // 校验邮箱格式是否有误
        if (!ui->email->hasAcceptableInput())
        {
            Toast::showMessage("输入邮箱有误!!!");
            return;
        }
        dataCenter->getAdminInfoByEmailAsync(email);
    }
    else
    {
        // 通过状态获取管理员信息
        model::AdminStatus adminStatus = static_cast<model::AdminStatus>(ui->userStatus->currentIndex());
        dataCenter->getAdminInfoByStatusAsync(page, adminStatus);
    }
}

void RoleTable::resetPaginator(int pageCount)
{
    if (paginator)
    {
        delete paginator;
    }

    paginator = new Paginator(pageCount, ui->PaginatorArea);
    paginator->move(0, 15);
    paginator->show();

    // 分页器信号
    connect(paginator, &Paginator::pageChanged, this, [=](int page) {
        getAdminList(page);
    });
}

void RoleTable::onInsertBtnClicked()
{
    // 显示新增对后台用户对话框
    model::AdminInfo adminInfo;
    EditUserDialog* editUserDlg = new EditUserDialog(nullptr, "新增后台用户", adminInfo);
    editUserDlg->exec();
    if (editUserDlg->getCommitResult())
    {
        // 如果用户点击了提交按钮，需要向服务器发送新增管理员信息的请求
        auto dataCenter = model::DataCenter::getInstance();
        dataCenter->newAdminAsync(adminInfo);
    }
    delete editUserDlg;
}
