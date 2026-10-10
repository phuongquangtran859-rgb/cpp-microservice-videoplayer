#ifndef ROLETABLE_H
#define ROLETABLE_H

#include <QWidget>
#include "paginator.h"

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

private slots:
    void onResetBtnClicked();
    void onQueryBtnClicked();
    // 将RoleTableItem添加到表格
    void updateRoleTable();
    // 新增按钮点击
    void onInsertBtnClicked();

private:
    Ui::RoleTable *ui;
    Paginator* paginator = nullptr; // 分页器指针

    // key为：选中、未选中 value：样式
    QMap<QString, QString> styleSheet;
};

#endif // ROLETABLE_H
