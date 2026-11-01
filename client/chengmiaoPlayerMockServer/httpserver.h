#ifndef HTTPSERVER_H
#define HTTPSERVER_H

#include "util.h"
#include <QObject>
#include <QHttpServer>
#include <QHttpServerRequest>
#include <QHttpServerResponse>

// 角色类型
enum RoleType
{
    SuperAdmin = 1, // 超级管理员
    Admin = 2, // 管理员
    User = 3, // 普通用户
    TempUser = 4 // 临时用户
};

class BarrageInfo
{
public:
    QString userId; // 发送弹幕用户
    QString barrageId; // 弹幕对应的视频id
    int64_t playTime; // 发送弹幕时当前播放时间
    QString text; // 弹幕内容

    BarrageInfo(const QString& userId = "", int64_t playTime = 0, const QString& text = "")
        : userId(userId)
        , playTime(playTime)
        , text(text)
    {}
};

class HttpServer : public QObject
{
    Q_OBJECT
public:
    static HttpServer* getInstance();
    bool init();
    void buildResponseData();

private:
    HttpServer();
    // 测试方法
    QHttpServerResponse hello(const QHttpServerRequest& req);
    QHttpServerResponse ping(const QHttpServerRequest& req);
    // 临时用户登录响应
    QHttpServerResponse tempLogin(const QHttpServerRequest& req);
    // 获取所有视频列表
    QHttpServerResponse allVideoList(const QHttpServerRequest& req);
    // 获取分类视频列表
    QHttpServerResponse typeVideoList(const QHttpServerRequest& req);
    // 获取标签视频列表
    QHttpServerResponse tagVideoList(const QHttpServerRequest& req);
    // 获取搜索视频列表
    QHttpServerResponse keyVideoList(const QHttpServerRequest& req);
    // 下载图片
    QHttpServerResponse downloadPhoto(const QHttpServerRequest& req);
    // 上传图片
    QHttpServerResponse uploadPhoto(const QHttpServerRequest& req);
    // 下载视频
    QHttpServerResponse downloadVideo(const QHttpServerRequest& req);
    // 上传视频
    QHttpServerResponse uploadVideo(const QHttpServerRequest& req);
    // 下载视频分片
    QHttpServerResponse downloadVideoSegmentation(const QString& fileName);
    // 获取弹幕数据
    QHttpServerResponse getBarrage(const QHttpServerRequest& req);
    // 更新视频播放数
    QHttpServerResponse setPlay(const QHttpServerRequest& req);
    // 检测视频是否被点赞过
    QHttpServerResponse judgeLike(const QHttpServerRequest& req);
    // 更新点赞数据
    QHttpServerResponse setLike(const QHttpServerRequest& req);
    // 新增弹幕
    QHttpServerResponse newBarrage(const QHttpServerRequest& req);
    // 获取用户信息
    QHttpServerResponse getUserInfo(const QHttpServerRequest& req);
    // 设置用户头像
    QHttpServerResponse setAvatar(const QHttpServerRequest& req);
    // 获取用户视频列表
    QHttpServerResponse userVideoList(const QHttpServerRequest& req);
    // 删除视频
    QHttpServerResponse removeVideo(const QHttpServerRequest& req);
    // 关注
    QHttpServerResponse newAttention(const QHttpServerRequest& req);
    // 取消关注
    QHttpServerResponse delAttention(const QHttpServerRequest& req);
    // 获取验证码
    QHttpServerResponse getCode(const QHttpServerRequest& req);
    // 短信登录
    QHttpServerResponse vcodeLogin(const QHttpServerRequest& req);
    // 密码登录
    QHttpServerResponse passwdLogin(const QHttpServerRequest& req);
    // session登录
    QHttpServerResponse sessionLogin(const QHttpServerRequest& req);
    // 退出登录
    QHttpServerResponse logout(const QHttpServerRequest& req);
    // 修改密码
    QHttpServerResponse setPassword(const QHttpServerRequest& req);
    // 修改昵称
    QHttpServerResponse setNickname(const QHttpServerRequest& req);
    // 新增视频信息
    QHttpServerResponse newVideo(const QHttpServerRequest& req);
    // 获取状态视频列表
    QHttpServerResponse statusVideoList(const QHttpServerRequest& req);
    // 视频审核
    QHttpServerResponse checkVideo(const QHttpServerRequest& req);
    // 上架视频
    QHttpServerResponse saleVideo(const QHttpServerRequest& req);
    // 下架视频
    QHttpServerResponse haltVideo(const QHttpServerRequest& req);
    // 获取管理员信息-通过手机号
    QHttpServerResponse getAdminByPhone(const QHttpServerRequest& req);
    // 获取管理员信息--通过状态
    QHttpServerResponse getAdminListByStatus(const QHttpServerRequest& req);
    // 新增管理员
    QHttpServerResponse newAdministrator(const QHttpServerRequest& req);
    // 编辑管理员
    QHttpServerResponse setAdministrator(const QHttpServerRequest& req);
    // 修改管理员状态
    QHttpServerResponse setStatus(const QHttpServerRequest& req);
    // 删除管理员
    QHttpServerResponse delAdministrator(const QHttpServerRequest& req);

private:
    static HttpServer* instance; // HttpServer的实例指针
    QHttpServer httpServer; // Qt封装的QHttpServer对象
    RoleType roleType = TempUser; // 默认为临时用户
    QMap<QString, QString> idPathTable; // 存放资源id和路径的映射关系
    QList<BarrageInfo> barrages; // 保存视频的弹幕数据
};

#endif // HTTPSERVER_H
