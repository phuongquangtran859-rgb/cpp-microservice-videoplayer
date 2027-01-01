#ifndef BARRAGEEDIT_H
#define BARRAGEEDIT_H

#include "login.h"
#include <QLineEdit>
#include <QPushButton>

class BarrageEdit : public QLineEdit
{
    Q_OBJECT
public:
    explicit BarrageEdit(QWidget *parent = nullptr);
    ~BarrageEdit();

    // 鼠标在编辑框中点击时
    virtual void mousePressEvent(QMouseEvent* event);

signals:
    // 通知PlayerPage发送该条弹幕
    void sendBulletScreen(const QString& text);

private slots:
    void onSendBsBtnClicked();

private:
    QPushButton* sendBSBtn;
    Login* login; // 登录窗口
};

#endif // BARRAGEEDIT_H
