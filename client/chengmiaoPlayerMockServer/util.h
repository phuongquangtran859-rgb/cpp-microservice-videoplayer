#include <QString>
#include <QDebug>
#include <QFileInfo>
#include <QFile>
#include <QByteArray>

static inline QString getFileName(const QString& path)
{
    QFileInfo fileInfo(path);
    return fileInfo.fileName();
}

// 封装一个“宏”作为打印日志的方式
#define TAG QString("[%1:%2]").arg(getFileName(__FILE__), QString::number(__LINE__))

// qDebug 打印字符串的时候, 就会⾃动加上 " "
#define LOG() qDebug().noquote() << TAG

// 读取文件的二进制内容，供图片下载响应使用。
static inline QByteArray loadFileToByteArray(const QString& fileName)
{
    QFile file(fileName);
    if (!file.open(QIODevice::ReadOnly))
    {
        LOG() << "文件打开失败:" << fileName << file.errorString();
        return QByteArray();
    }
    return file.readAll();
}

// 写文件操作: 将QByteArray中的内容, 写到指定的文件中
static inline void writeByteArrayToFile(const QString fileName, const QByteArray& content)
{
    QFile file(fileName);
    bool ok = file.open(QFile::WriteOnly);
    if (!ok)
    {
        LOG() << "打开文件失败!";
        return;
    }
    file.write(content);
    file.flush();
    file.close();
}
