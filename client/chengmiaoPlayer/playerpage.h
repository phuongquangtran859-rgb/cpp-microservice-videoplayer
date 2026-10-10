#ifndef PLAYERPAGE_H
#define PLAYERPAGE_H

#include <QWidget>
#include "volume.h"
#include "playspeed.h"

namespace Ui {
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

private slots:
    void onVolumeBtnClicked(); // 音量调节
    void onSpeedBtnClicked(); // 倍速播放
    void onLkeImageBtnClicked(); // 点赞

private:
    void moveWindows(const QPoint& point);

private:
    Ui::PlayerPage *ui;
    QPoint dragPos;
    Volume* volume;
    PlaySpeed* playSpeed;
};

#endif // PLAYERPAGE_H
