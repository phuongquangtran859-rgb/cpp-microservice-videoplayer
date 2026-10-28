#ifndef MPVPLAYER_H
#define MPVPLAYER_H

#include <QObject>
#include <QWidget>
#include "client.h"

class MpvPlayer : public QObject
{
    Q_OBJECT
public:
    explicit MpvPlayer(QWidget* videoRenderWnd = nullptr, QObject *parent = nullptr);
    ~MpvPlayer();

    // 处理mpv的事件
    void handleMpvEvent(mpv_event* event);

    // 加载视频
    void startPlay(const QString& videoPath);

    // 播放和暂停
    void play();
    void pause();

    // 倍速播放
    void setPlaySpeed(double speed);

    // 静音模式
    void setMute(bool isMuted);

    // 设置音量大小
    void setVolume(int64_t volume);

    // 设置视频播放位置
    void setCurrentPlayPosition(int64_t seconds);

    // 获取整个视频的当前播放时间
    int64_t getPlayTime() const;

    // 获取视频首帧图
    static QString getVideoFirstFrame(const QString& videoPath);

public slots:
    void onMpvEvents();

signals:
    // 当订阅的事件发⽣时，触发该信号，利⽤Qt的信号槽机制处理
    void mpvEvents();

    // 通知界面更新当前播放时间
    void playPositionChanged(int64_t seconds);

    // 整个视频播放结束信号
    void endOfPlaylist();

    // 总时长变化
    void durationChanged(int64_t duration);

private:
    mpv_handle* mpv = nullptr;
    // 统计视频播放的当前全局时间
    int64_t curPlayTime = 0;
};

#endif // MPVPLAYER_H
