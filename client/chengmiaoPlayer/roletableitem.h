#ifndef ROLETABLEITEM_H
#define ROLETABLEITEM_H

#include <QWidget>
#include "./model/data.h"

namespace Ui {
class RoleTableItem;
}

class RoleTableItem : public QWidget
{
    Q_OBJECT

public:
    // 添加int参数
    explicit RoleTableItem(QWidget *parent, const model::AdminInfo& adminInfo, int seqNumber);
    ~RoleTableItem();

private:
    // 将用户信息更新到界面
    void updateUI(int seqNumber);
    // 初始化样式表
    void initStyleSheet();
    // 检测当前登录用户是否是管理员自己
    bool logUserIsAdminSelf(const QString& text);

private slots:
    // 编辑按钮点击
    void onEditBtnClicked();
    // 状态按钮点击
    void onStatusBtnClicked();
    // 删除按钮点击
    void onDeleteBtnClicked();

private:
    Ui::RoleTableItem *ui;
    model::AdminInfo adminInfo;
    QHash<QString, QString> styleSheet;
};

#endif // ROLETABLEITEM_H
