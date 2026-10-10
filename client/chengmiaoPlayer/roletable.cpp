#include "roletable.h"
#include "ui_roletable.h"
#include "util.h"
#include "roletableitem.h"
#include "edituserdialog.h"

RoleTable::RoleTable(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::RoleTable)
{
    ui->setupUi(this);

    // 创建分页器并显示
    paginator = new Paginator(20, ui->PaginatorArea);
    paginator->move(-5, 15);
    paginator->show();

    initStyle();

    ui->userStatus->addItem("全部分类");
    ui->userStatus->addItem("启用");
    ui->userStatus->addItem("停用");
    ui->userStatus->setCurrentIndex(0);

    // 限制编辑框只能输入手机号-1xxxxxxxxxx，x表示一个0~9的数字
    QRegularExpression regExp("^1\\d{10}$");
    QValidator* validator = new QRegularExpressionValidator(regExp, this);
    ui->phone->setValidator(validator);

    connect(ui->resetBtn, &QPushButton::clicked, this, &RoleTable::onResetBtnClicked);
    connect(ui->queryBtn, &QPushButton::clicked, this, &RoleTable::onQueryBtnClicked);
    connect(ui->insertBtn, &QPushButton::clicked, this, &RoleTable::onInsertBtnClicked);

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
    ui->phone->setText("");
    ui->userStatus->setCurrentText(0);
    LOG() << "重置按钮点击";
}

void RoleTable::onQueryBtnClicked()
{
    // 让重置按钮高亮，查询按钮非高亮
    ui->queryBtn->setStyleSheet(styleSheet["选中"]);
    ui->resetBtn->setStyleSheet(styleSheet["未选中"]);
    LOG() << "查询按钮点击";
}

void RoleTable::updateRoleTable()
{
    // 添加RoleTableItem到表中
    for (int i = 0; i < 10; i++)
    {
        RoleTableItem* item = new RoleTableItem(this, i + 1);
        ui->layout->addWidget(item);
    }
}

void RoleTable::onInsertBtnClicked()
{
    // 显示新增对后台用户对话框
    EditUserDialog* editUserDlg = new EditUserDialog(nullptr, "新增后台用户");
    editUserDlg->exec();
    delete editUserDlg;
}
