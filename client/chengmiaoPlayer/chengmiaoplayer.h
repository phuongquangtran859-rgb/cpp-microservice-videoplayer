#ifndef CHENGMIAOPLAYER_H
#define CHENGMIAOPLAYER_H

#include <QWidget>

QT_BEGIN_NAMESPACE
namespace Ui {
class chengmiaoPlayer;
}
QT_END_NAMESPACE

enum StackedWidgetPage
{
    HomePage,
    MyselfPage,
    AdminPage,
    UploadPage
};

class chengmiaoPlayer : public QWidget
{
    Q_OBJECT

public:
    explicit chengmiaoPlayer(QWidget *parent = nullptr);
    ~chengmiaoPlayer() override;

private slots:
    void onSwitchPage(int pageId);

private:
    // 鼠标单击
    void mousePressEvent(QMouseEvent* event);

    // 鼠标移动事件
    void mouseMoveEvent(QMouseEvent* event);

private:
    // 设置界面的UI部分
    void initUI();

    // 绑定信号槽
    void connectSignalAndSlot();

    // 重置页面切换按钮
    void resetswitchBtnInfo(int pageId);

private:
    Ui::chengmiaoPlayer *ui;
    QPoint dragPos;
};
#endif // CHENGMIAOPLAYER_H
