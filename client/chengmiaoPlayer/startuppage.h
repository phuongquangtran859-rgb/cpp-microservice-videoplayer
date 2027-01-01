#ifndef STARTUPPAGE_H
#define STARTUPPAGE_H

#include <QDialog>

class StartupPage : public QDialog
{
    Q_OBJECT
public:
    explicit StartupPage(QDialog *parent = nullptr);

    // 开启定时器
    void startTimer();

private:
    // 标记临时用户是否登录成功
    bool loginSuccess = false;
    // 获取用户信息是否成功
    bool mySelfInfoSuccess = false;
};

#endif // STARTUPPAGE_H
