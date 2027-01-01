#ifndef CHENGMIAOPLAYERSERVER_H
#define CHENGMIAOPLAYERSERVER_H

#include <QWidget>

QT_BEGIN_NAMESPACE
namespace Ui {
class chengmiaoPlayerServer;
}
QT_END_NAMESPACE

class chengmiaoPlayerServer : public QWidget
{
    Q_OBJECT

public:
    explicit chengmiaoPlayerServer(QWidget *parent = nullptr);
    ~chengmiaoPlayerServer() override;

private:
    Ui::chengmiaoPlayerServer *ui;
};
#endif // CHENGMIAOPLAYERSERVER_H
