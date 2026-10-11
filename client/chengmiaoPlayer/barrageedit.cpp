#include "barrageedit.h"
#include "util.h"

BarrageEdit::BarrageEdit(QWidget *parent)
    : QLineEdit{parent}
{
    // 设置边界框的尺寸
    setFixedSize(1030, 32);
    setPlaceholderText("这个视频在说什么...");
    setMaxLength(30);
    setTextMargins(12, 6, 0, 7); // 左 上 右 下

    // 初始化发送按钮
    sendBSBtn = new QPushButton(this);
    sendBSBtn->setFixedSize(58, 28);
    sendBSBtn->setText("发送");
    sendBSBtn->setCursor(QCursor(Qt::ArrowCursor));
    sendBSBtn->setStyleSheet("background-color : #3ECEFE;"
                             "border-radius : 4px;"
                             "color : #FFFFFF;"
                             "font-size : 14px;"
                             "font-family : 微软雅黑;");
    sendBSBtn->move(width() - sendBSBtn->width() - 2, 2);

    connect(sendBSBtn, &QPushButton::clicked, this, &BarrageEdit::onSendBsBtnClicked);
}

void BarrageEdit::onSendBulletScreenBtn()
{
    emit sendBulletScreen(this->text());
}

void BarrageEdit::onSendBsBtnClicked()
{
    LOG() << "发送弹幕: " << text();
    onSendBulletScreenBtn();
}
