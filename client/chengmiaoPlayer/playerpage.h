#ifndef PLAYERPAGE_H
#define PLAYERPAGE_H

#include <QWidget>
#include <QFrame>
#include <QMap>
#include <QList>
#include "volume.h"
#include "playspeed.h"
#include "mpv/mpvplayer.h"
#include "playslider.h"
#include "bulletscreenitem.h"

namespace Ui
{
    class PlayerPage;
}

class PlayerPage : public QWidget
{
    Q_OBJECT

public:
    explicit PlayerPage(QWidget *parent = nullptr);
    ~PlayerPage();
    // 鼠标按下
    void mousePressEvent(QMouseEvent* event);
    // 鼠标移动
    void mouseMoveEvent(QMouseEvent* event);
    // 加载视频
    void startPlaying(const QString& videoFilePath);   
    // 加载弹幕数据
    void buildBulletScreenData();

protected:
    void showEvent(QShowEvent* event) override;
    void hideEvent(QHideEvent* event) override;
    void moveEvent(QMoveEvent* event) override;
    void resizeEvent(QResizeEvent* event) override;

private slots:
    void onVolumeBtnClicked(); // 音量调节
    void onSpeedBtnClicked(); // 倍速播放
    void onLkeImageBtnClicked(); // 点赞
    void onplayBtnClicked(); // 播放视频
    void onplaySpeedChanged(double speed); // 倍速播放
    void onsetVolume(int volumeRatio); // 音量调节
    void onPlayPositionChanged(int64_t playtime); // 播放位置改变
    void onsetPlayProgress(double playRatio); // 设置播放进度
    void onBulletScreenClicked(); // 弹幕开关控制
    void onsendBulletScreenBtnClicked(const QString& text); // 发送弹幕

private:
    // 移动窗口控件
    void moveWindows(const QPoint& point);
    // 将秒变换为：xx:xx:xx 格式时间
    QString secondToTime(int64_t second);
    // 弹幕区域布局
    void initBarrageArea();
    // 将弹幕窗口对齐到视频区域
    void updateBarrageAreaGeometry();
    // 显示弹幕
    void showBulletScreen();

private:
    Ui::PlayerPage *ui;
    QPoint dragPos;
    Volume* volume;
    PlaySpeed* playSpeed;

    // 添加MpvPlayer的对象
    MpvPlayer* mpvPlayer = nullptr;
    bool isPlay = false; // 默认情况下暂停
    int64_t playTime = 0; // 当前播放时长
    QString videoFilePath; // 保存当前视频路径，供再次播放使用

    // 弹幕相关信息
    QDialog* barrageArea = nullptr;
    QFrame* top = nullptr;
    QFrame* middle = nullptr;
    QFrame* bottom = nullptr;
    QMap<int64_t, QList<BulletScreenInfo>> bulletScreenLists; // 临时保存弹幕数据
    QList<BulletScreenInfo> bulletScreenList;
    bool isStartBS = true; // 是否开启弹幕，默认弹幕开启
};

#endif // PLAYERPAGE_H
