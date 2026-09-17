#ifndef AVATARBUTTON_H
#define AVATARBUTTON_H

#include <QWidget>
#include <QPushButton>
#include <QLabel>

class AvatarButton : public QPushButton
{
    Q_OBJECT
public:
    explicit AvatarButton(QWidget *parent = nullptr);

    void changeMode(bool isShow);

private:
    // 鼠标进入
    void enterEvent(QEnterEvent* event);

    // 鼠标离开
    void leaveEvent(QEvent* event);

private:
    QLabel* mask; // 遮罩层
    bool isShow; // 是否显示遮罩层
};

#endif // AVATARBUTTON_H
