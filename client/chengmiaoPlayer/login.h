#ifndef LOGIN_H
#define LOGIN_H

#include <QWidget>

namespace Ui {
class Login;
}

class Login : public QWidget
{
    Q_OBJECT

public:
    explicit Login(QWidget *parent = nullptr);
    ~Login();

    void reset();

private slots:
    // 密码登录
    void onPasswordBtnClicked();
    // 邮箱登录
    void onEmailBtnClicked();
    // 获取验证码
    void onAuthcodeBtnClicked();
    // 登录或注册
    void onLoginAndRegisterBtnClicked();
    // 立即注册按钮
    void onRegisterBtnClicked();
    // 获取邮箱验证码成功
    void onAuthcodeDone(const QString& authcodeId);
    // 密码登录
    void onLoginNowBtnClicked();

signals:
    void loginSuccess();

private:
    Ui::Login *ui;
    QString authcodeId; // 获取邮箱验证码成功后返回，后序操作需要用到
};

#endif // LOGIN_H
