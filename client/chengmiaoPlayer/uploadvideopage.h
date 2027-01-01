#ifndef UPLOADVIDEOPAGE_H
#define UPLOADVIDEOPAGE_H

#include <QWidget>
#include "./mpv/mpvplayer.h"

namespace Ui
{
class UploadVideoPage;
}

class UploadVideoPage : public QWidget
{
    Q_OBJECT

public:
    explicit UploadVideoPage(QWidget *parent = nullptr);
    ~UploadVideoPage();
    // 设置上传文件的名称
    void setVideoTitle(const QString& videoPath);
    // 重置界面数据
    void resetPage();

private slots:
    void onCommitVideoClicked();
    void onLineEditTextChanged(const QString& text);
    void onPlainEditTextChanged();
    // 更改视频封面图按钮槽函数
    void onChangeButtonClicked();
    // QComboBox中分类选择改变槽函数
    void onUpdateTags(const QString& kind);
    // 上传视频完成
    void onUploadVideoDone(const QString& videoId);
    // 获取视频总时长完成
    void getDurationDone(int64_t duration);

private:
    // 将kind下标签以按钮形式展示在界面上
    void addTagsByKind(const QString& kind);
    // 上传视频封面图
    void uploadPhoto(const QString& photoPath);

signals:
    void switchMyselfPage(int pageId);

private:
    Ui::UploadVideoPage *ui;
    QString videoPath;
    QString videoFileId;
    bool isUploadVideoOk = false;
    QString coverImageId;
    bool isUploadPhotoOk = false;
    MpvPlayer* mpvPlayer = nullptr;
    int64_t duration;
    bool isDurationOk = false;
};

#endif // UPLOADVIDEOPAGE_H
