#ifndef ROLETABLE_H
#define ROLETABLE_H

#include <QWidget>
#include "paginator.h"
#include "./model/data.h"

namespace Ui {
class RoleTable;
}

class RoleTable : public QWidget
{
    Q_OBJECT

public:
    explicit RoleTable(QWidget *parent = nullptr);
    ~RoleTable();

private:
    void initStyle();
    // 将RoleTableItem添加到表格
    void updateRoleTable();
    // 获取管理员列表
    void getAdminList(int page);
    // 重置分页器
    void resetPaginator(int pageCount);

private slots:
    void onResetBtnClicked();
    void onQueryBtnClicked();
    // 新增按钮点击
    void onInsertBtnClicked();

private:
    Ui::RoleTable *ui;
    Paginator* paginator = nullptr; // 分页器指针
    // key为：选中、未选中 value：样式
    QMap<QString, QString> styleSheet;
    int page = 1;
    model::AdminStatus adminStatus;
};

#endif // ROLETABLE_H
