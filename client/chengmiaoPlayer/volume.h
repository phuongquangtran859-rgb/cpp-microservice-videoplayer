#ifndef VOLUME_H
#define VOLUME_H

#include <QWidget>

namespace Ui {
class Volume;
}

class Volume : public QWidget
{
    Q_OBJECT

public:
    explicit Volume(QWidget *parent = nullptr);
    ~Volume();

    int getVolume() const;

signals:
    void setVolume(int volumeRatio); // 该信号通知PlayerPage⻚⾯，完成⾳量调节设置

private:
    bool eventFilter(QObject* watched, QEvent* event);

    void calcVolume();

private:
    Ui::Volume *ui;
    int volumeRatio = 34; // 保存音量数值大小
};

#endif // VOLUME_H
