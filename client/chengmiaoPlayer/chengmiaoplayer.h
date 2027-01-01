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
    ~chengmiaoPlayer() override;

    // 获取实例
    static chengmiaoPlayer* getInstance();
    // 是否显示系统页面按钮
    void showSystemPageBtn(bool isShow);
    // 切换到其他用户页面，即我的页面但显示其他用户信息
    void switchToUserInfoPage(const QString& userId);
    // 该方法内部只桌UI界面切换，不做数据的更新处理
    void onSwitchPageUI(int pageId);

private slots:
    void onSwitchPage(int pageId);

private:
    // 鼠标单击
    void mousePressEvent(QMouseEvent* event);

    // 鼠标移动事件
    void mouseMoveEvent(QMouseEvent* event);

private:
    // 将构造函数私有化
    chengmiaoPlayer(QWidget* parent = nullptr);

    // 设置界面的UI部分
    void initUI();

    // 绑定信号槽
    void connectSignalAndSlot();

    // 重置页面切换按钮
    void resetswitchBtnInfo(int pageId);

private:
    Ui::chengmiaoPlayer *ui;
    QPoint dragPos;
    // 添加单例实例
    static chengmiaoPlayer* instance;
};
#endif // CHENGMIAOPLAYER_H
