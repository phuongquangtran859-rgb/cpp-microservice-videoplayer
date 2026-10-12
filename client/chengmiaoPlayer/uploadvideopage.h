#ifndef UPLOADVIDEOPAGE_H
#define UPLOADVIDEOPAGE_H

#include <QWidget>

namespace Ui {
class UploadVideoPage;
}

class UploadVideoPage : public QWidget
{
    Q_OBJECT

public:
    explicit UploadVideoPage(QWidget *parent = nullptr);
    ~UploadVideoPage();

private slots:
    void onCommitVideoClicked();
    void onLineEditTextChanged(const QString& text);
    void onPlainEditTextChanged();
    // 更改视频封面图按钮槽函数
    void onChangeButtonClicked();
    // QComboBox中分类选择改变槽函数
    void onUpdateTags(const QString& kind);
    // 将kind下标签以按钮形式展示在界面上
    void addTagsByKind(const QString& kind);

signals:
    void switchMyselfPage(int pageId);

private:
    Ui::UploadVideoPage *ui;
};

#endif // UPLOADVIDEOPAGE_H
