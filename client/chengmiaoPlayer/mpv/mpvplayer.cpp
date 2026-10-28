#include "mpvplayer.h"
#include "util.h"
#include <QCoreApplication>
#include <QProcess>
#include <QDir>

static void wakeup(void* ctx)
{
    MpvPlayer* mpvPlayer = (MpvPlayer*)ctx;
    emit mpvPlayer->mpvEvents();
}

MpvPlayer::MpvPlayer(QWidget *videoRenderWnd, QObject *parent)
    : QObject{parent}
{
    // 设置程序区域
    // 区域设置决定了程序在运⾏时如何处理各种本地化相关操作，比如：日期格式、数字格式、货币符号等
    // LC_NUMERIC: 设置数字格式(包括小数点和千位分隔符)
    // C：表示使用C标准的默认区域设置
    std::setlocale(LC_NUMERIC, "C");

    // 创建mpv实例
    mpv = mpv_create();
    if (mpv == nullptr)
    {
        LOG() << "创建mpv实例失败";
        throw std::runtime_error("can't create mpv instance!!!");
    }

    // 设置视频渲染窗口
    if (videoRenderWnd)
    {
        int64_t wid = videoRenderWnd->winId();
        mpv_set_option(mpv, "wid", MPV_FORMAT_INT64, &wid);
    }
    else
    {
        // 此处不需要播放视频，让视频在mpv后台加载成功即可
        // 禁止视频画面 以及 音频输出
        // vo：表示视频输出  ao：表示音频输出
        // vo：null 表示禁止视频输出
        // ao：null 表示禁止音频输出
        mpv_set_option_string(mpv, "vo", "null");
        mpv_set_option_string(mpv, "ao", "null");
    }

    // 注册需要监控的时间
    // mpv中常⻅时间
    /* duration：视频的总时⻓
     * time-pos：当前播放进度
     * volume：当前⾳量
     * mute：是否静⾳
     * speed：播放速度
     * pause：播放是否暂停
     */
    mpv_observe_property(mpv, 0, "time-pos", MPV_FORMAT_INT64);

    // 订阅 duration 属性
    mpv_observe_property(mpv, 0, "duration", MPV_FORMAT_DOUBLE);

    // 设置mpv内部事件触发时的回到函数wakeup
    // 通过应用程序的主事件循环处理mpv事件
    connect(this, &MpvPlayer::mpvEvents,
            this, &MpvPlayer::onMpvEvents, Qt::QueuedConnection);
    mpv_set_wakeup_callback(mpv, wakeup, this);

    // 初始化mpv实例
    if (mpv_initialize(mpv) < 0)
    {
        LOG() << "初始化mpv失败";
        mpv_destroy(mpv);
        throw std::runtime_error("init mpv instance failed!!!");
    }

    // 在 Qt 销毁窗口前停止 mpv 线程，释放视频渲染资源
    connect(QCoreApplication::instance(), &QCoreApplication::aboutToQuit,
            this, [this]() {
        if (mpv)
        {
            mpv_set_wakeup_callback(mpv, nullptr, nullptr);
            mpv_terminate_destroy(mpv);
            mpv = nullptr;
        }
    });
}

MpvPlayer::~MpvPlayer()
{
    // 先撤销唤醒回调，再等待 mpv 线程退出。
    if (mpv)
    {
        mpv_set_wakeup_callback(mpv, nullptr, nullptr);
        mpv_terminate_destroy(mpv);
        mpv = nullptr;
    }
}

void MpvPlayer::startPlay(const QString &videoPath)
{
    // 发送加载视频命令，播放视频
    // 注意：mpv在加载视频时，视频路径中如果包含中文，需要将其转成utf8格式编码
    const QByteArray c_filename = videoPath.toUtf8();
    const char* args[] = {"loadfile", c_filename.data(), NULL};
    mpv_command_async(mpv, 0, args);
}

void MpvPlayer::play()
{
    // pause：设置播放器的暂停状态，可以设置为暂停或播放
    int s = 0;
    mpv_set_property_async(mpv, 0, "pause", MPV_FORMAT_FLAG, &s);
}

void MpvPlayer::pause()
{
    int s = 1;
    mpv_set_property_async(mpv, 0, "pause", MPV_FORMAT_FLAG, &s);
}

void MpvPlayer::setPlaySpeed(double speed)
{
    mpv_set_property_async(mpv, 0, "speed", MPV_FORMAT_DOUBLE, &speed);
}

void MpvPlayer::setMute(bool isMuted)
{
    int flag = isMuted ? 1 : 0;
    mpv_set_property_async(mpv, 0, "mute", MPV_FORMAT_FLAG, &flag);
}

void MpvPlayer::setVolume(int64_t volume)
{
    mpv_set_property_async(mpv, 0, "volume", MPV_FORMAT_INT64, &volume);
}

void MpvPlayer::setCurrentPlayPosition(int64_t seconds)
{
    mpv_set_property_async(mpv, 0, "time-pos", MPV_FORMAT_INT64, &seconds);
}

int64_t MpvPlayer::getPlayTime() const
{
    return curPlayTime;
}

QString MpvPlayer::getVideoFirstFrame(const QString &videoPath)
{
    QString ffmpegPath = QDir::currentPath() + "/ffmpeg/ffmpeg.exe";
    QString firstFrame = QDir::currentPath() + "/firstFrame.png";

    // 构造截图命令
    // 注意：不要将参数的参数对应的值放到一个字符串中
    // 猜测：ffmpeg工具在解析命令时，可能是将参数的和值分开来解析的，即需要先解析出参数，然后在解析出参数的值
    // 放到一个字符串中，可能就会被当成某个参数 或者 某个参数的值来进行处理
    QStringList cmd;
    cmd << "-ss" << "00:00:00"
        << "-i" << videoPath
        << "-vframes" << "1"
        << firstFrame;

    // 创建进程，让该进程调用ffmpeg工具完成截图
    QProcess ffmpegProcess;
    ffmpegProcess.start(ffmpegPath, cmd);

    // 等待进程截图完成，-1：无限等待，直到进程结束
    if (!ffmpegProcess.waitForFinished(-1))
    {
        LOG() << "ffmpeg 进程执行失败";
        return "";
    }

    // 返回视频首帧图的路径
    return firstFrame;
}

void MpvPlayer::onMpvEvents()
{
    // 处理所有事件，直到事件队列为空
    while (mpv)
    {
        mpv_event* event = mpv_wait_event(mpv, 0);
        if (event->event_id == MPV_EVENT_NONE)
        {
            break;
        }
        // 处理特定事件
        handleMpvEvent(event);
    }
}

void MpvPlayer::handleMpvEvent(mpv_event *event)
{
    switch (event->event_id)
    {
    case MPV_EVENT_PROPERTY_CHANGE:
    {
        // 属性发生变化的事件
        mpv_event_property* eventProperty = (mpv_event_property*)event->data;
        // bug：在没有播放视频时，该属性可能会发生，此时eventProperty->data为空
        // 该种情况需要过滤掉，否则程序会崩溃
        if (eventProperty->data == nullptr)
        {
            return;
        }
        if (strcmp(eventProperty->name, "time-pos") == 0)
        {
            // 获取当前分片的起始播放时间
            double segmentStartTime = 0;
            mpv_get_property(mpv, "demuxer-start-time", MPV_FORMAT_DOUBLE, &segmentStartTime);

            // 获取当前分片的播放时间
            double segmentCurrentTime = 0;
            mpv_get_property(mpv, "time-pos", MPV_FORMAT_DOUBLE, &segmentCurrentTime);

            curPlayTime = (int64_t)(segmentStartTime + segmentCurrentTime - 1);
            LOG() << curPlayTime;

            // 发生信号，通知界面更新当前播放时间
            emit playPositionChanged(curPlayTime);
        }
        else if (strcmp(eventProperty->name, "duration") == 0)
        {
            int64_t duration = (int64_t)*(double*)eventProperty->data;
            emit durationChanged(duration);
        }
        break;
    }
    case MPV_EVENT_END_FILE:
    {
        mpv_event_end_file* endFile = (mpv_event_end_file*)event->data;
        if (endFile->reason == MPV_END_FILE_REASON_EOF)
        {
            // 检测是否最后一个视频分片播放结束
            int64_t playlistCount = -1;
            int64_t playlistPos = -1;
            mpv_get_property(mpv, "playlist-count", MPV_FORMAT_INT64, &playlistCount);
            mpv_get_property(mpv, "playlist-pos", MPV_FORMAT_INT64, &playlistPos);

            if (playlistCount > 0 && playlistPos == playlistCount - 1)
            {
                LOG() << "整个视频播放结束";
                emit endOfPlaylist();
            }
            else
            {
                LOG()<<"单个视频分片播放结束";
            }
        }
        break;
    }
    case MPV_EVENT_SHUTDOWN:
    {
        mpv_terminate_destroy(mpv);
        mpv = nullptr;
        break;
    }
    default:
        break;
    }
}
