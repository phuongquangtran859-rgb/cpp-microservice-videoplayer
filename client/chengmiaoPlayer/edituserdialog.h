#ifndef EDITUSERDIALOG_H
#define EDITUSERDIALOG_H

#include <QWidget>
#include <QDialog>
#include "model/data.h"

namespace Ui {
class EditUserDialog;
}

class EditUserDialog : public QDialog
{
    Q_OBJECT

public:
    explicit EditUserDialog(QWidget *parent, const QString& text, model::AdminInfo& adminInfo);
    ~EditUserDialog();
    bool getCommitResult() const; // 确认用户是否提交
    void setEmailEditReadOnly(bool isReadOnly = true);

private slots:
    void onSubmitBtnClicked();
    // 取消按钮点击
    void onCancelBtnClicked();

private:
    Ui::EditUserDialog *ui;
    model::AdminInfo& adminInfo; // 保存管理员信息
    bool isCommit = true; // 确认是否提交
};

#endif // EDITUSERDIALOG_H
