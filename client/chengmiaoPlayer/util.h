#ifndef UTIL_H
#define UTIL_H

#include <QString>
#include <QDateTime>
#include <QFileInfo>
#include <QDebug>
#include <QFile>
#include <QPixmap>
#include <QIcon>
#include <QPainter>
#include <QPainterPath>

// 从文件路径中提取文件名
static inline QString getFileName(const QString& filePath)
{
    QFileInfo fileInfo(filePath);
    return fileInfo.fileName();
}

// 封装日志宏
#define TAG QString("[%1:%2]").arg(getFileName(__FILE__), QString::number(__LINE__))

// 默认情况下, qDebug在输出字符串的时候会自动加上"". 可能有时候会干扰调试信息的可读性
// noquote()是QDebug中的一个成员函数, 用于制定在输出时不会自动为字符串添加引号
#define LOG() qDebug().noquote() << TAG

/*
 * qDebug() << "输出信息";
 * LOG() << "输出信息";
 */

// 读文件操作: 从指定文件中, 读取所有的二进制内容, 将其保存到QByteArray中
static inline QByteArray loadFileToByteArray(const QString& fileName)
{
    QFile file(fileName);
    bool ok = file.open(QFile::ReadOnly);
    if (!ok)
    {
        LOG() << "文件打开失败";
        return QByteArray();
    }

    QByteArray content = file.readAll();
    file.close();
    return content;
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

static inline QIcon makeCircleIcon(const QByteArray& imageData, int radius)
{
    QPixmap pixmap;
    pixmap.loadFromData(imageData);
    if (pixmap.isNull())
    {
        return QIcon();
    }

    // 图片: 40 * 20 -> 宽高比: 2 : 1, Qt::IgnoreAspectRatio作用: 忽略缩放过程中的宽高比 60 * 60 -> 1 : 1
    // 此处忽略没有如何问题, 因为头像 18 * 18, 宽高比没有发生变化
    // Qt::SmoothTransformation: 平滑的转换算法, 缩放只后的图片质量更高, 缺陷: 可能会牺牲一些速度
    pixmap = pixmap.scaled(radius * 2, radius * 2, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);

    // 将pixmap裁剪成圆形的
    // 先要创建绘图设备(画布)--透明
    QPixmap output = QPixmap(pixmap.size());
    output.fill(Qt::transparent); // 将绘图设备的背景设置成透明
    QPainter painter(&output);
    painter.setRenderHint(QPainter::Antialiasing);

    // 创建圆形裁剪路径
    QPainterPath path;
    path.addEllipse(0, 0, radius * 2, radius * 2);
    // 设置裁剪路径, 裁剪路径的作用: 限制绘图操作的范围, 只有在裁剪路径内的区域才会被裁剪
    painter.setClipPath(path);

    painter.drawPixmap(0, 0, pixmap);

    QIcon icon(output);

    return icon;
}

static QString intToString(int64_t value)
{
    if (value < 10000)
    {
        return QString::number(value);
    }
    else
    {
        return QString::asprintf("%.1lf万", value / 10000.0);
    }
}

static QString intToString2(int64_t value)
{
    if (value < 10000)
    {
        return QString::number(value);
    }
    else
    {
        return QString::asprintf("%.2lfw", value / 10000.0);
    }
}

// 2579915079@qq.com -> 257******@qq.com
static QString hideEmail(const QString& email)
{
    int pos = email.indexOf('@');
    return email.left(3) + QString(pos - 3, '*') + email.mid(pos);
}

static QString formatDate(const QString& dateStr)
{
    // 定义输入格式
    QString inputFormat = "yyyy-MMM-dd HH:mm:ss";

    // 定义输出格式
    QString outputFormat = "M-dd HH:mm:ss";

    // 使用 QDate::fromString 解析日期
    const QString datePart = dateStr.trimmed();
    QDateTime date = QDateTime::fromString(datePart, inputFormat);

    QString newDate;
    if (date.isValid())
    {
        // 使用 toString 转换为新的格式
        newDate = date.toString(outputFormat);
        LOG() << datePart << "-" << newDate;
    }
    else
    {
        qDebug() << "Invalid date format";
    }

    return newDate;
}

#endif // UTIL_H
