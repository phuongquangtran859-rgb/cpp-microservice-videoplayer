#include "httpserver.h"
#include <QHttpServerResponse>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonParseError>
#include <QJsonArray>
#include <QDir>
#include <QUrlQuery>

HttpServer* HttpServer::instance = nullptr;

HttpServer *HttpServer::getInstance()
{
    if (nullptr == instance)
    {
        instance = new HttpServer;
    }
    return instance;
}

bool HttpServer::init()
{
    buildResponseData();

    // 绑定ip地址和port端口号
    int ret = httpServer.listen(QHostAddress::Any, 8000);

    // hello请求绑定路由规则
    httpServer.route("/hello", [=](const QHttpServerRequest& req) {
        return this->hello(req);
    });
    // ping请求绑定具体的响应处理
    httpServer.route("/ping", [=](const QHttpServerRequest& request){
        return this->ping(request);
    });
    // 临时登录
    httpServer.route("/HttpService/tempLogin", [=](const QHttpServerRequest& req) {
        return this->tempLogin(req);
    });
    // 获取所有视频列表
    httpServer.route("/HttpService/allVideoList", [=](const QHttpServerRequest& req) {
        return this->allVideoList(req);
    });
    // 获取分类视频列表
    httpServer.route("/HttpService/typeVideoList", [=](const QHttpServerRequest& req) {
        return this->typeVideoList(req);
    });
    // 获取标签视频列表
    httpServer.route("/HttpService/tagVideoList", [=](const QHttpServerRequest& req) {
        return this->tagVideoList(req);
    });
    // 获取搜索视频列表
    httpServer.route("/HttpService/keyVideoList", [=](const QHttpServerRequest& req) {
        return this->keyVideoList(req);
    });
    // 下载图片
    httpServer.route("/HttpService/downloadPhoto", [=](const QHttpServerRequest& req) {
        return this->downloadPhoto(req);
    });
    // 上传图片
    httpServer.route("/HttpService/uploadPhoto", [=](const QHttpServerRequest& req) {
        return this->uploadPhoto(req);
    });
    // 下载视频文件
    httpServer.route("/HttpService/downloadVideo", [=](const QHttpServerRequest& req) {
        return this->downloadVideo(req);
    });
    // 下载视频分片文件
    httpServer.route("/videos/", [=](const QString& fileName) {
        return this->downloadVideoSegmentation(fileName);
    });
    // 上传视频文件
    httpServer.route("/HttpService/uploadVideo", [=](const QHttpServerRequest& req) {
        return this->uploadVideo(req);
    });
    // 获取弹幕数据
    httpServer.route("/HttpService/getBarrage", [=](const QHttpServerRequest& req) {
        return this->getBarrage(req);
    });
    // 更新播放次数
    httpServer.route("/HttpService/setPlay", [=](const QHttpServerRequest& req) {
        return this->setPlay(req);
    });
    // 检测是否是否被点赞过
    httpServer.route("/HttpService/judgeLike", [=](const QHttpServerRequest& req) {
        return this->judgeLike(req);
    });
    // 更新点赞数
    httpServer.route("/HttpService/setLike", [=](const QHttpServerRequest& req) {
        return this->setLike(req);
    });
    // 新增弹幕
    httpServer.route("/HttpService/newBarrage", [=](const QHttpServerRequest& req) {
        return this->newBarrage(req);
    });
    // 获取用户信息
    httpServer.route("/HttpService/getUserInfo", [=](const QHttpServerRequest& req) {
        return this->getUserInfo(req);
    });
    // 设置用户头像id
    httpServer.route("/HttpService/setAvatar", [=](const QHttpServerRequest& req) {
        return this->setAvatar(req);
    });
    // 获取用户视频列表
    httpServer.route("/HttpService/userVideoList", [=](const QHttpServerRequest& req) {
        return this->userVideoList(req);
    });
    // 关注
    httpServer.route("/HttpService/newAttention", [=](const QHttpServerRequest& req) {
        return this->newAttention(req);
    });
    // 取消关注
    httpServer.route("/HttpService/delAttention", [=](const QHttpServerRequest& req) {
        return this->delAttention(req);
    });
    // 获取验证码
    httpServer.route("/HttpService/getCode", [=](const QHttpServerRequest& req) {
        return this->getCode(req);
    });
    // 删除视频
    httpServer.route("/HttpService/removeVideo", [=](const QHttpServerRequest& req) {
        return this->removeVideo(req);
    });
    // 验证码登录
    httpServer.route("/HttpService/vcodeLogin", [=](const QHttpServerRequest& req) {
        return this->vcodeLogin(req);
    });
    // 密码登录
    httpServer.route("/HttpService/passwdLogin", [=](const QHttpServerRequest& req) {
        return this->passwdLogin(req);
    });
    // session登录
    httpServer.route("/HttpService/sessionLogin", [=](const QHttpServerRequest& req) {
        return this->sessionLogin(req);
    });
    // 退出登录
    httpServer.route("/HttpService/logout", [=](const QHttpServerRequest& req) {
        return this->logout(req);
    });
    // 修改密码
    httpServer.route("/HttpService/setPassword", [=](const QHttpServerRequest& req) {
        return this->setPassword(req);
    });
    // 修改昵称
    httpServer.route("/HttpService/setNickname", [=](const QHttpServerRequest& req) {
        return this->setNickname(req);
    });
    // 新增视频信息
    httpServer.route("/HttpService/newVideo", [=](const QHttpServerRequest& req) {
        return this->newVideo(req);
    });
    // 获取状态视频列表
    httpServer.route("/HttpService/statusVideoList", [=](const QHttpServerRequest& req) {
        return this->statusVideoList(req);
    });
    // 视频审核
    httpServer.route("/HttpService/checkVideo", [=](const QHttpServerRequest& req) {
        return this->checkVideo(req);
    });
    // 上架视频
    httpServer.route("/HttpService/saleVideo", [=](const QHttpServerRequest& req) {
        return this->saleVideo(req);
    });
    // 下架视频
    httpServer.route("/HttpService/haltVideo", [=](const QHttpServerRequest& req) {
        return this->haltVideo(req);
    });
    // 获取管理员信息-通过邮箱
    httpServer.route("/HttpService/getAdminByEmail", [=](const QHttpServerRequest& req) {
        return this->getAdminByEmail(req);
    });
    // 获取管理员信息--通过状态
    httpServer.route("/HttpService/getAdminListByStatus", [=](const QHttpServerRequest& req) {
        return this->getAdminListByStatus(req);
    });
    // 新增管理员
    httpServer.route("/HttpService/newAdministrator", [=](const QHttpServerRequest& req) {
        return this->newAdministrator(req);
    });
    // 编辑管理员
    httpServer.route("/HttpService/setAdministrator", [=](const QHttpServerRequest& req) {
        return this->setAdministrator(req);
    });
    // 修改管理员的状态
    httpServer.route("/HttpService/setStatus", [=](const QHttpServerRequest& req) {
        return this->setStatus(req);
    });
    // 删除管理员
    httpServer.route("/HttpService/delAdministrator", [=](const QHttpServerRequest& req) {
        return this->delAdministrator(req);
    });

    return ret == 8000;
}

void HttpServer::buildResponseData()
{
    // 获取所有视频列表中：用户头像id、视频封面id与具体图片资源路径的映射关系
    // 该模块下的所有id都是从10000开始的
    int resourceId = 10000;
    for(int i = 0; i < 100; ++i)
    {
        idPathTable.insert(QString::number(resourceId++), "/images/touxiang.png");
        idPathTable.insert(QString::number(resourceId++), "/images/videoImage.png");
        idPathTable.insert(QString::number(resourceId++), "/videos/111.m3u8");
    }

    // 获取分类视频列表中：用户头像id、视频封面id与具体图片资源路径的映射关系
    // 该模块下的所有id都是从20000开始的
    resourceId = 20000;
    for(int i = 0; i < 100; ++i)
    {
        idPathTable.insert(QString::number(resourceId++), "/images/touxiang1.png");
        idPathTable.insert(QString::number(resourceId++), "/images/videoImage1.png");
        idPathTable.insert(QString::number(resourceId++), "/videos/111.m3u8");
    }

    // 获取标签视频列表中：用户头像id、视频封面id与具体图片资源路径的映射关系
    // 该模块下的所有id都是从30000开始的
    resourceId = 30000;
    for(int i = 0; i < 100; ++i)
    {
        idPathTable.insert(QString::number(resourceId++), "/images/touxiang2.png");
        idPathTable.insert(QString::number(resourceId++), "/images/videoImage2.png");
        idPathTable.insert(QString::number(resourceId++), "/videos/111.m3u8");
    }

    // 获取搜索视频列表中：用户头像id、视频封面id与具体图片资源路径的映射关系
    // 该模块下的所有id都是从40000开始的
    resourceId = 40000;
    for(int i = 0; i < 100; ++i)
    {
        idPathTable.insert(QString::number(resourceId++), "/images/touxiang3.png");
        idPathTable.insert(QString::number(resourceId++), "/images/videoImage3.png");
        idPathTable.insert(QString::number(resourceId++), "/videos/111.m3u8");
    }

    // 获取用户视频列表中：用户头像id、视频封面id与具体图片资源路径的映射关系
    // 该模块下的所有id都是从50000开始的
    resourceId = 50000;
    for(int i = 0; i < 100; ++i)
    {
        idPathTable.insert(QString::number(resourceId++), "/images/touxiang3.png");
        idPathTable.insert(QString::number(resourceId++), "/images/videoImage3.png");
        idPathTable.insert(QString::number(resourceId++), "/videos/111.m3u8");
    }

    // 上传视频id从60000开始
    idPathTable.insert(QString::number(60000), "/videos/");

    // 获取用户视频列表中：用户头像id、视频封面id与具体图片资源路径的映射关系
    // 该模块下的所有id都是从70000开始的
    resourceId = 70000;
    for (int i = 0; i < 200; i++)
    {
        idPathTable.insert(QString::number(resourceId++), "/images/touxiang3.png");
        idPathTable.insert(QString::number(resourceId++), "/images/fengjing.png");
        idPathTable.insert(QString::number(resourceId++), "/videos/111.m3u8");
    }
}

HttpServer::HttpServer()
{}

QHttpServerResponse HttpServer::hello(const QHttpServerRequest &req)
{
    QJsonDocument docReq = QJsonDocument::fromJson(req.body());
    const QJsonObject& jsonReq = docReq.object();
    LOG() << "[hello]收到hello请求, requestId = " << jsonReq["requestId"].toString();

    // 2. 构造响应体
    QJsonObject jsonResp;
    jsonResp["requestId"] = jsonReq["requestId"].toString();
    jsonResp["errorCode"] = 0;
    jsonResp["errorMsg"] = "";

    QJsonObject jsonBody;
    jsonBody["hello"] = "world";
    jsonResp["data"] = jsonBody;

    // 3. 返回响应
    QJsonDocument docResp;
    docResp.setObject(jsonResp);

    QHttpServerResponse httpResp(docResp.toJson(), QHttpServerResponse::StatusCode::Ok);
    httpResp.setHeader("Content-Type", "application/json; charset=utf-8");
    return httpResp;
}

QHttpServerResponse HttpServer::ping(const QHttpServerRequest &req)
{
    QJsonDocument docReq = QJsonDocument::fromJson(req.body());
    const QJsonObject& jsonReq = docReq.object();
    LOG() << "[ping]收到ping请求, requestId = " << jsonReq["requestId"].toString();

    // 2. 构造响应体
    QJsonObject jsonResp;
    jsonResp["requestId"] = jsonReq["requestId"].toString();
    jsonResp["errorCode"] = 0;
    jsonResp["errorMsg"] = "";

    QJsonObject jsonBody;
    jsonBody["ping"] = "pang";
    jsonResp["data"] = jsonBody;

    // 3. 返回响应
    QJsonDocument docResp;
    docResp.setObject(jsonResp);

    QHttpServerResponse httpResp(docResp.toJson(), QHttpServerResponse::StatusCode::Ok);
    httpResp.setHeader("Content-Type", "application/json; charset=utf-8");
    return httpResp;
}

QHttpServerResponse HttpServer::tempLogin(const QHttpServerRequest &req)
{
    QJsonDocument docReq = QJsonDocument::fromJson(req.body());
    const QJsonObject& jsonReq = docReq.object();
    LOG() << "[tempLogin]收到tempLogin请求, requestId = " << jsonReq["requestId"].toString();

    // 2. 构造响应体
    QJsonObject jsonResp;
    jsonResp["requestId"] = jsonReq["requestId"].toString();
    jsonResp["errorCode"] = 0;
    jsonResp["errorMsg"] = "";

    QJsonObject jsonBody;
    QString sessionId = QUuid::createUuid().toString();
    sessionId = sessionId.mid(25, 12);
    jsonBody["sessionId"] = sessionId;
    jsonResp["result"] = jsonBody;

    // 3. 返回响应
    QJsonDocument docResp;
    docResp.setObject(jsonResp);

    QHttpServerResponse httpResp(docResp.toJson(), QHttpServerResponse::StatusCode::Ok);
    httpResp.setHeader("Content-Type", "application/json; charset=utf-8");
    return httpResp;
}

QHttpServerResponse HttpServer::allVideoList(const QHttpServerRequest &req)
{
    // 1. 获取到请求中的数据
    QJsonDocument docReq = QJsonDocument::fromJson(req.body());
    const QJsonObject& jsonReq = docReq.object();
    LOG() << "[allVideoList]收到allVideoList请求, requestId = " << jsonReq["requestId"].toString();

    // 2. 构造响应体
    QJsonObject jsonResp;
    jsonResp["requestId"] = jsonReq["requestId"].toString();
    jsonResp["errorCode"] = 0;
    jsonResp["errorMsg"] = "";

    // 构造result部分
    int pageCount = jsonReq["pageCount"].toInt();
    QJsonObject resultJsonObj;
    resultJsonObj["totalCount"] = pageCount;

    int videoId = 10000;
    int userId = 10000;
    int resourceId = 10000;
    int fileId = 10000;
    QJsonArray videoLists;
    for (int i = 0; i < pageCount; i++)
    {
        QJsonObject videoJsonObj;
        videoJsonObj["videoId"] = QString::number(videoId++);
        videoJsonObj["userId"] = QString::number(userId++);
        videoJsonObj["userAvatarId"] = QString::number(resourceId++);
        videoJsonObj["nickname"] = "用户昵称";
        videoJsonObj["photoFileId"] = QString::number(resourceId++);
        videoJsonObj["videoFileId"] = QString::number(resourceId++);
        videoJsonObj["likeCount"] = 1234;
        videoJsonObj["playCount"] = 3456;
        videoJsonObj["videoSize"] = 10240;
        videoJsonObj["videoDesc"] = "【北京旅游攻略】一条视频告诉你去了北京该怎么玩"
                                    "一条视频告诉你去了北京该怎么玩一条视频告诉你去了北京该怎么玩"
                                    "一条视频告诉你去了北京该怎么玩一条视频告诉你去了北京该怎么玩"
                                    "一条视频告诉你去了北京该怎么玩一条视频告诉你去了北京该怎么玩"
                                    "一条视频告诉你去了北京该怎么玩一条视频告诉你去了北京该怎么玩"
                                    "一条视频告诉你去了北京该怎么玩一条视频告诉你去了北京该怎么玩"
                                    "一条视频告诉你去了北京该怎么玩~";
        videoJsonObj["videoTitle"] = "【北京旅游攻略】一条视频告诉你去了北京该怎么玩";
        videoJsonObj["videoDuration"] = 10;
        videoJsonObj["videoUpTime"] = "9-16 12:28:58";

        videoLists.append(videoJsonObj);
    }
    resultJsonObj["videoList"] = videoLists;
    jsonResp["result"] = resultJsonObj;

    // 3. 返回响应
    QJsonDocument docResp;
    docResp.setObject(jsonResp);

    QHttpServerResponse httpResp(docResp.toJson(), QHttpServerResponse::StatusCode::Ok);
    httpResp.setHeader("Content-Type", "application/json; charset=utf-8");
    return httpResp;
}

QHttpServerResponse HttpServer::typeVideoList(const QHttpServerRequest &req)
{
    // 1. 获取到请求中的数据
    QJsonDocument docReq = QJsonDocument::fromJson(req.body());
    const QJsonObject& jsonReq = docReq.object();
    LOG() << "[typeVideoList]收到typeVideoList请求, requestId = " << jsonReq["requestId"].toString();

    // 2. 构造响应体
    QJsonObject jsonResp;
    jsonResp["requestId"] = jsonReq["requestId"].toString();
    jsonResp["errorCode"] = 0;
    jsonResp["errorMsg"] = "";

    // 构造result部分
    int pageCount = jsonReq["pageCount"].toInt();
    pageCount = 10;
    QJsonObject resultJsonObj;
    resultJsonObj["totalCount"] = 100;

    int videoId = 20000;
    int userId = 20000;
    int resourceId = 20000;
    int fileId = 20000;
    QJsonArray videoLists;
    for (int i = 0; i < pageCount; i++)
    {
        QJsonObject videoJsonObj;
        videoJsonObj["videoId"] = QString::number(videoId++);
        videoJsonObj["userId"] = QString::number(userId++);
        videoJsonObj["userAvatarId"] = QString::number(resourceId++);
        videoJsonObj["nickname"] = "用户昵称";
        videoJsonObj["photoFileId"] = QString::number(resourceId++);
        videoJsonObj["videoFileId"] = QString::number(resourceId++);
        videoJsonObj["likeCount"] = 1234;
        videoJsonObj["playCount"] = 3456;
        videoJsonObj["videoSize"] = 10240;
        videoJsonObj["videoDesc"] = "【北京旅游攻略】一条视频告诉你去了北京该怎么玩"
                                    "一条视频告诉你去了北京该怎么玩一条视频告诉你去了北京该怎么玩"
                                    "一条视频告诉你去了北京该怎么玩一条视频告诉你去了北京该怎么玩"
                                    "一条视频告诉你去了北京该怎么玩一条视频告诉你去了北京该怎么玩"
                                    "一条视频告诉你去了北京该怎么玩一条视频告诉你去了北京该怎么玩"
                                    "一条视频告诉你去了北京该怎么玩一条视频告诉你去了北京该怎么玩"
                                    "一条视频告诉你去了北京该怎么玩~";
        videoJsonObj["videoTitle"] = "【北京旅游攻略】一条视频告诉你去了北京该怎么玩";
        videoJsonObj["videoDuration"] = 10;
        videoJsonObj["videoUpTime"] = "9-16 12:28:58";

        videoLists.append(videoJsonObj);
    }
    resultJsonObj["videoList"] = videoLists;
    jsonResp["result"] = resultJsonObj;

    // 3. 返回响应
    QJsonDocument docResp;
    docResp.setObject(jsonResp);

    QHttpServerResponse httpResp(docResp.toJson(), QHttpServerResponse::StatusCode::Ok);
    httpResp.setHeader("Content-Type", "application/json; charset=utf-8");
    return httpResp;
}

QHttpServerResponse HttpServer::tagVideoList(const QHttpServerRequest &req)
{
    // 1. 获取到请求中的数据
    QJsonDocument docReq = QJsonDocument::fromJson(req.body());
    const QJsonObject& jsonReq = docReq.object();
    LOG() << "[tagVideoList]收到tagVideoList请求, requestId = " << jsonReq["requestId"].toString();

    // 2. 构造响应体
    QJsonObject jsonResp;
    jsonResp["requestId"] = jsonReq["requestId"].toString();
    jsonResp["errorCode"] = 0;
    jsonResp["errorMsg"] = "";

    // 构造result部分
    int pageCount = jsonReq["pageCount"].toInt();
    pageCount = 13;
    QJsonObject resultJsonObj;
    resultJsonObj["totalCount"] = 100;

    int videoId = 30000;
    int userId = 30000;
    int resourceId = 30000;
    int fileId = 30000;
    QJsonArray videoLists;
    for (int i = 0; i < pageCount; i++)
    {
        QJsonObject videoJsonObj;
        videoJsonObj["videoId"] = QString::number(videoId++);
        videoJsonObj["userId"] = QString::number(userId++);
        videoJsonObj["userAvatarId"] = QString::number(resourceId++);
        videoJsonObj["nickname"] = "用户昵称";
        videoJsonObj["photoFileId"] = QString::number(resourceId++);
        videoJsonObj["videoFileId"] = QString::number(resourceId++);
        videoJsonObj["likeCount"] = 1234;
        videoJsonObj["playCount"] = 3456;
        videoJsonObj["videoSize"] = 10240;
        videoJsonObj["videoDesc"] = "【北京旅游攻略】一条视频告诉你去了北京该怎么玩"
                                    "一条视频告诉你去了北京该怎么玩一条视频告诉你去了北京该怎么玩"
                                    "一条视频告诉你去了北京该怎么玩一条视频告诉你去了北京该怎么玩"
                                    "一条视频告诉你去了北京该怎么玩一条视频告诉你去了北京该怎么玩"
                                    "一条视频告诉你去了北京该怎么玩一条视频告诉你去了北京该怎么玩"
                                    "一条视频告诉你去了北京该怎么玩一条视频告诉你去了北京该怎么玩"
                                    "一条视频告诉你去了北京该怎么玩~";
        videoJsonObj["videoTitle"] = "【北京旅游攻略】一条视频告诉你去了北京该怎么玩";
        videoJsonObj["videoDuration"] = 10;
        videoJsonObj["videoUpTime"] = "9-16 12:28:58";

        videoLists.append(videoJsonObj);
    }
    resultJsonObj["videoList"] = videoLists;
    jsonResp["result"] = resultJsonObj;

    // 3. 返回响应
    QJsonDocument docResp;
    docResp.setObject(jsonResp);

    QHttpServerResponse httpResp(docResp.toJson(), QHttpServerResponse::StatusCode::Ok);
    httpResp.setHeader("Content-Type", "application/json; charset=utf-8");
    return httpResp;
}

QHttpServerResponse HttpServer::keyVideoList(const QHttpServerRequest &req)
{
    // 1. 获取到请求中的数据
    QJsonDocument docReq = QJsonDocument::fromJson(req.body());
    const QJsonObject& jsonReq = docReq.object();
    LOG() << "[keyVideoList]收到keyVideoList请求, requestId = " << jsonReq["requestId"].toString();
    LOG() << jsonReq["searchKey"].toString();

    // 2. 构造响应体
    QJsonObject jsonResp;
    jsonResp["requestId"] = jsonReq["requestId"].toString();
    jsonResp["errorCode"] = 0;
    jsonResp["errorMsg"] = "";

    // 构造result部分
    int pageCount = jsonReq["pageCount"].toInt();
    pageCount = 1;
    QJsonObject resultJsonObj;
    resultJsonObj["totalCount"] = 100;

    int videoId = 40000;
    int userId = 40000;
    int resourceId = 40000;
    int fileId = 40000;
    QJsonArray videoLists;
    for (int i = 0; i < pageCount; i++)
    {
        QJsonObject videoJsonObj;
        videoJsonObj["videoId"] = QString::number(videoId++);
        videoJsonObj["userId"] = QString::number(userId++);
        videoJsonObj["userAvatarId"] = QString::number(resourceId++);
        videoJsonObj["nickname"] = "用户昵称";
        videoJsonObj["photoFileId"] = QString::number(resourceId++);
        videoJsonObj["videoFileId"] = QString::number(resourceId++);
        videoJsonObj["likeCount"] = 1234;
        videoJsonObj["playCount"] = 3456;
        videoJsonObj["videoSize"] = 10240;
        videoJsonObj["videoDesc"] = "【北京旅游攻略】一条视频告诉你去了北京该怎么玩"
                                    "一条视频告诉你去了北京该怎么玩一条视频告诉你去了北京该怎么玩"
                                    "一条视频告诉你去了北京该怎么玩一条视频告诉你去了北京该怎么玩"
                                    "一条视频告诉你去了北京该怎么玩一条视频告诉你去了北京该怎么玩"
                                    "一条视频告诉你去了北京该怎么玩一条视频告诉你去了北京该怎么玩"
                                    "一条视频告诉你去了北京该怎么玩一条视频告诉你去了北京该怎么玩"
                                    "一条视频告诉你去了北京该怎么玩~";
        videoJsonObj["videoTitle"] = "【北京旅游攻略】一条视频告诉你去了北京该怎么玩";
        videoJsonObj["videoDuration"] = 10;
        videoJsonObj["videoUpTime"] = "9-16 12:28:58";

        videoLists.append(videoJsonObj);
    }
    resultJsonObj["videoList"] = videoLists;
    jsonResp["result"] = resultJsonObj;

    // 3. 返回响应
    QJsonDocument docResp;
    docResp.setObject(jsonResp);

    QHttpServerResponse httpResp(docResp.toJson(), QHttpServerResponse::StatusCode::Ok);
    httpResp.setHeader("Content-Type", "application/json; charset=utf-8");
    return httpResp;
}

QHttpServerResponse HttpServer::downloadPhoto(const QHttpServerRequest &req)
{
    // 从URL中解析出查询字符串
    QUrlQuery query(req.url());
    QString fileId = query.queryItemValue("fileId");
    LOG() << "[downloadPhoto]收到downloadPhoto请求";

    // 构造图片路径
    QDir dir(QDir::currentPath());
    dir.cdUp();
    dir.cdUp();
    QString imagePath = dir.absolutePath();
    imagePath += idPathTable[fileId];
    LOG() << imagePath;

    // 读取图片数据
    QByteArray imageData = loadFileToByteArray(imagePath);

    // 构造HTTP响应并返回给客户端
    QHttpServerResponse httpResp(imageData, QHttpServerResponse::StatusCode::Ok);
    httpResp.setHeader("Content-Type", "application/octet-stream");
    return httpResp;
}

QHttpServerResponse HttpServer::uploadPhoto(const QHttpServerRequest &req)
{
    // 从URL中解析出查询字符串
    QUrlQuery query(req.url());
    QString requestId = query.queryItemValue("requestId");
    QString sessionId = query.queryItemValue("sessionId");
    LOG() << "[uploadPhoto]收到uploadPhoto请求, requestId = " << requestId << ", sessionId = " << sessionId;

    // 解析出图片数据
    QByteArray imageData = req.body();

    // 构造图片路径
    QDir dir(QDir::currentPath());
    dir.cdUp();
    dir.cdUp();
    QString imagePath = dir.absolutePath();
    imagePath += "/images/temp.png";
    LOG() << imagePath;
    writeByteArrayToFile(imagePath, imageData);

    // 设置图片id和图片在服务器中路径的对应关系
    idPathTable["1000"] = "/images/temp.png";

    // 构造响应
    QJsonObject resultJson;
    resultJson["fileId"] = "1000";

    QJsonObject jsonResp;
    jsonResp["requestId"] = requestId;
    jsonResp["errorCode"] = 0;
    jsonResp["errorMsg"] = "";
    jsonResp["result"] = resultJson;

    // 返回响应
    QJsonDocument docResp;
    docResp.setObject(jsonResp);

    // 构造HTTP响应并返回给客户端
    QHttpServerResponse httpResp(docResp.toJson(), QHttpServerResponse::StatusCode::Ok);
    httpResp.setHeader("Content-Type", "application/octet-stream");
    return httpResp;
}

QHttpServerResponse HttpServer::downloadVideo(const QHttpServerRequest &req)
{
    // 从URL中解析出查询字符串
    QUrlQuery query(req.url());
    QString fileId = query.queryItemValue("fileId");
    LOG() << "[downloadVideo]收到downloadVideo请求";

    // 构造图片路径
    QDir dir(QDir::currentPath());
    dir.cdUp();
    dir.cdUp();
    QString imagePath = dir.absolutePath();
    imagePath += idPathTable[fileId];
    LOG() << imagePath;

    // 读取图片数据
    QByteArray imageData = loadFileToByteArray(imagePath);

    // 构造HTTP响应并返回给客户端
    QHttpServerResponse httpResp(imageData, QHttpServerResponse::StatusCode::Ok);
    httpResp.setHeader("Content-Type", "application/octet-stream");
    return httpResp;
}

QHttpServerResponse HttpServer::uploadVideo(const QHttpServerRequest &req)
{
    // 从URL中解析出查询字符串
    QUrlQuery query(req.url());
    QString requestId = query.queryItemValue("requestId");
    LOG() << "[uploadVideo]收到uploadVideo请求, requestId = " << requestId;

    // 解析出图片数据
    QByteArray videoData = req.body();

    // 构造图片路径
    QDir dir(QDir::currentPath());
    dir.cdUp();
    dir.cdUp();
    QString videoPath = dir.absolutePath();
    videoPath += idPathTable["60000"];
    videoPath += "222.mp4";
    LOG() << videoPath;

    // 将视频数据写入到文件
    writeByteArrayToFile(videoPath, videoData);

    // 构造http响应体
    QJsonObject jsonResp;
    jsonResp["requestId"] = requestId;
    jsonResp["errorCode"] = 0;
    jsonResp["errorMsg"] = "";

    QJsonObject resultJson;
    resultJson["fileId"] = "60000";
    jsonResp["result"] = resultJson;

    // 返回响应
    QJsonDocument docResp;
    docResp.setObject(jsonResp);

    // 构造HTTP响应并返回给客户端
    QHttpServerResponse httpResp(docResp.toJson(), QHttpServerResponse::StatusCode::Ok);
    httpResp.setHeader("Content-Type", "application/json; charset=utf-8");
    return httpResp;
}

QHttpServerResponse HttpServer::downloadVideoSegmentation(const QString &fileName)
{
    // 构造图片路径
    QDir dir(QDir::currentPath());
    dir.cdUp();
    dir.cdUp();
    QString videoPath = dir.absolutePath();
    videoPath += "/videos/" + fileName;
    LOG() << videoPath;

    // 读取图片数据
    QByteArray videoData = loadFileToByteArray(videoPath);

    // 构造HTTP响应并返回给客户端
    QHttpServerResponse httpResp(videoData, QHttpServerResponse::StatusCode::Ok);
    httpResp.setHeader("Content-Type", "application/octet-stream");
    return httpResp;
}

QHttpServerResponse HttpServer::getBarrage(const QHttpServerRequest &req)
{
    // 1. 获取到请求中数据
    QJsonDocument docReq = QJsonDocument::fromJson(req.body());
    const QJsonObject& jsonReq = docReq.object();
    LOG() << "[getBarrage]收到getBarrage请求, requestId = " << jsonReq["requestId"].toString();

    // 构造一批弹幕数据
    QString videoId = jsonReq["videoId"].toString();

    // 构造不同时间点的弹幕数据
    QList<BarrageInfo> barrageList;
    for (int i = 0; i < 3; i++)
    {
        int playTime = i + 2;
        BarrageInfo barrageInfo("1000001", playTime, "我是弹幕" + QString::number(i));
        barrageList.append(barrageInfo);
    }

    // 构造相同时间点的弹幕数据
    for (int i = 0; i < 5; i++)
    {
        int playTime = 3;
        BarrageInfo barrageInfo("1000001", playTime, "我是第" + QString::number(playTime) + "秒的弹幕" + QString::number(i));
        barrageList.append(barrageInfo);
    }

    // 2. 构造响应体
    QJsonObject jsonResp;
    jsonResp["requestId"] = jsonReq["requestId"].toString();
    jsonResp["errorCode"] = 0;
    jsonResp["errorMsg"] = "";

    QJsonArray barrageArray;
    for (int i = 0; i < barrageList.size(); i++)
    {
        BarrageInfo& barrageInfo = barrageList[i];
        QJsonObject barrageJson;
        barrageJson["barrageId"] = "50000" + QString::number(i);
        barrageJson["userId"] = barrageInfo.userId;
        barrageJson["barrageTime"] = barrageInfo.playTime;
        barrageJson["barrageContent"] = barrageInfo.text;
        barrageArray.append(barrageJson);
    }
    QJsonObject resultJsonObj;
    resultJsonObj["barrageList"] = barrageArray;
    jsonResp["result"] = resultJsonObj;

    // 3. 返回响应
    QJsonDocument docResp;
    docResp.setObject(jsonResp);

    QHttpServerResponse httpResp(docResp.toJson(), QHttpServerResponse::StatusCode::Ok);
    httpResp.setHeader("Content-Type", "application/json; charset=utf-8");
    return httpResp;
}

QHttpServerResponse HttpServer::setPlay(const QHttpServerRequest &req)
{
    // 1. 获取到请求中数据
    QJsonDocument docReq = QJsonDocument::fromJson(req.body());
    const QJsonObject& jsonReq = docReq.object();
    LOG() << "[setPlay]收到setPlay请求, requestId = " << jsonReq["requestId"].toString();

    QString videoId = jsonReq["videoId"].toString();
    LOG() << "视频" << videoId << "播放次数更新成功";

    // 2. 构造响应体
    QJsonObject jsonResp;
    jsonResp["requestId"] = jsonReq["requestId"].toString();
    jsonResp["errorCode"] = 0;
    jsonResp["errorMsg"] = "";

    // 3. 返回响应
    QJsonDocument docResp;
    docResp.setObject(jsonResp);

    QHttpServerResponse httpResp(docResp.toJson(), QHttpServerResponse::StatusCode::Ok);
    httpResp.setHeader("Content-Type", "application/json; charset=utf-8");
    return httpResp;
}

QHttpServerResponse HttpServer::judgeLike(const QHttpServerRequest &req)
{
    // 1. 获取到请求中数据
    QJsonDocument docReq = QJsonDocument::fromJson(req.body());
    const QJsonObject& jsonReq = docReq.object();
    LOG() << "[judgeLike]收到judgeLike请求, requestId = " << jsonReq["requestId"].toString();

    QString videoId = jsonReq["videoId"].toString();
    LOG() << "视频" << videoId << "播放次数更新成功";

    // 2. 构造响应体
    QJsonObject jsonResp;
    jsonResp["requestId"] = jsonReq["requestId"].toString();
    jsonResp["errorCode"] = 0;
    jsonResp["errorMsg"] = "";

    QJsonObject resultJson;
    resultJson["isLike"] = true;
    jsonResp["result"] = resultJson;

    // 3. 返回响应
    QJsonDocument docResp;
    docResp.setObject(jsonResp);

    QHttpServerResponse httpResp(docResp.toJson(), QHttpServerResponse::StatusCode::Ok);
    httpResp.setHeader("Content-Type", "application/json; charset=utf-8");
    return httpResp;
}

QHttpServerResponse HttpServer::setLike(const QHttpServerRequest &req)
{
    // 1. 获取到请求中数据
    QJsonDocument docReq = QJsonDocument::fromJson(req.body());
    const QJsonObject& jsonReq = docReq.object();
    LOG() << "[setLike]收到judgeLike请求, requestId = " << jsonReq["requestId"].toString();

    QString videoId = jsonReq["videoId"].toString();
    LOG() << "视频" << videoId << "播放次数更新成功";

    // 2. 构造响应体
    QJsonObject jsonResp;
    jsonResp["requestId"] = jsonReq["requestId"].toString();
    jsonResp["errorCode"] = 0;
    jsonResp["errorMsg"] = "";

    // 3. 返回响应
    QJsonDocument docResp;
    docResp.setObject(jsonResp);

    QHttpServerResponse httpResp(docResp.toJson(), QHttpServerResponse::StatusCode::Ok);
    httpResp.setHeader("Content-Type", "application/json; charset=utf-8");
    return httpResp;
}

QHttpServerResponse HttpServer::newBarrage(const QHttpServerRequest &req)
{
    // 1. 获取到请求中数据
    QJsonDocument docReq = QJsonDocument::fromJson(req.body());
    const QJsonObject& jsonReq = docReq.object();
    LOG() << "[newBarrage]收到newBarrage请求, requestId = " << jsonReq["requestId"].toString();

    QString videoId = jsonReq["videoId"].toString();
    BarrageInfo barrageInfo;
    QJsonObject barrageJson = jsonReq["barrageInfo"].toObject();
    barrageInfo.text = barrageJson["barrageContent"].toString();
    barrageInfo.playTime = barrageJson["barrageTime"].toInteger();
    LOG() << "视频" << videoId << "新增弹幕: " << barrageInfo.text << " " << barrageInfo.playTime;

    // 2. 构造响应体
    QJsonObject jsonResp;
    jsonResp["requestId"] = jsonReq["requestId"].toString();
    jsonResp["errorCode"] = 0;
    jsonResp["errorMsg"] = "";

    // 3. 返回响应
    QJsonDocument docResp;
    docResp.setObject(jsonResp);

    QHttpServerResponse httpResp(docResp.toJson(), QHttpServerResponse::StatusCode::Ok);
    httpResp.setHeader("Content-Type", "application/json; charset=utf-8");
    return httpResp;
}

QHttpServerResponse HttpServer::getUserInfo(const QHttpServerRequest &req)
{
    // 1. 获取到请求中数据
    QJsonDocument docReq = QJsonDocument::fromJson(req.body());
    const QJsonObject& jsonReq = docReq.object();
    const QString userId = jsonReq["userId"].toString();
    LOG() << "[getUserInfo]收到getUserInfo请求, requestId = " << jsonReq["requestId"].toString() << ", userId = " << userId;

    // 2. 构造响应体
    QJsonObject jsonResp;
    jsonResp["requestId"] = jsonReq["requestId"].toString();
    jsonResp["errorCode"] = 0;
    jsonResp["errorMsg"] = "";

    // 3. 构造用户信息
    QJsonObject userInfoJson;
    if (userId.isEmpty())
    {
        // 当前用户个人信息
        userInfoJson["userId"] = "100001"; // 用户id
        userInfoJson["email"] = "2579915079@qq.com"; // 用户手机号码
        userInfoJson["nickname"] = "张三"; // 用户昵称
        // 角色类型：0-未知用户 1-超级管理员 2-普通管理员 3-普通用户 4-临时用户
        QJsonArray roleTypeArray;
        roleTypeArray.append(2);
        userInfoJson["roleType"] = roleTypeArray; // 用户角色
        // 身份类型: 0-位置 1-C端用户 2-B端用户
        QJsonArray identityTypeArray;
        identityTypeArray.append(2);
        userInfoJson["identityType"] = identityTypeArray; // 用户身份
        userInfoJson["likeCount"] = 12345; // 点赞数
        userInfoJson["playCount"] = 12346; // 播放数
        userInfoJson["followedCount"] = 123; // 关注数
        userInfoJson["followerCount"] = 123; // 粉丝数
        // 用户状态：0-无状态 1-启用 2-禁用-用户状态主要是给管理员页面使用
        userInfoJson["userStatus"] = 0; // 管理员状态
        userInfoJson["isFollowing"] = 0; // 用户是否被关注
        userInfoJson["userMemo"] = ""; // 备注信息
        userInfoJson["userCTime"] = ""; // 用户创建时间
        userInfoJson["avatarFileId"] = "10000"; // 用户头像id
    }
    else
    {
        // 其他用户个人信息
        userInfoJson["userId"] = "100002"; // 用户id
        userInfoJson["email"] = "2579915079@qq.com"; // 用户手机号码
        userInfoJson["nickname"] = "李四"; // 用户昵称
        // 角色类型：0-未知用户 1-超级管理员 2-普通管理员 3-普通用户 4-临时用户
        QJsonArray roleTypeArray;
        roleTypeArray.append(4);
        userInfoJson["roleType"] = roleTypeArray; // 用户角色
        // 身份类型: 0-位置 1-C端用户 2-B端用户
        QJsonArray identityTypeArray;
        identityTypeArray.append(1);
        userInfoJson["identityType"] = identityTypeArray; // 用户身份
        userInfoJson["likeCount"] = 23456; // 点赞数
        userInfoJson["playCount"] = 23457; // 播放数
        userInfoJson["followedCount"] = 234; // 关注数
        userInfoJson["followerCount"] = 234; // 粉丝数
        // 用户状态：0-无状态 1-启用 2-禁用-用户状态主要是给管理员页面使用
        userInfoJson["userStatus"] = 0; // 管理员状态
        userInfoJson["isFollowing"] = 1; // 用户是否被关注
        userInfoJson["userMemo"] = ""; // 备注信息
        userInfoJson["userCTime"] = ""; // 用户创建时间
        userInfoJson["avatarFileId"] = "20000"; // 用户头像id
    }

    QJsonObject resultJson;
    resultJson["userInfo"] = userInfoJson;
    jsonResp["result"] = resultJson;
    LOG() << jsonResp;

    // 4. 返回响应
    QJsonDocument docResp;
    docResp.setObject(jsonResp);

    QHttpServerResponse httpResp(docResp.toJson(), QHttpServerResponse::StatusCode::Ok);
    httpResp.setHeader("Content-Type", "application/json; charset=utf-8");
    return httpResp;
}

QHttpServerResponse HttpServer::setAvatar(const QHttpServerRequest &req)
{
    // 1. 获取到请求中数据
    QJsonDocument docReq = QJsonDocument::fromJson(req.body());
    const QJsonObject& jsonReq = docReq.object();
    LOG() << "[setAvatar]收到setAvatar请求, requestId = " << jsonReq["requestId"].toString();

    // 2. 构造响应体
    QJsonObject jsonResp;
    jsonResp["requestId"] = jsonReq["requestId"].toString();
    jsonResp["errorCode"] = 0;
    jsonResp["errorMsg"] = "";

    // 3. 返回响应
    QJsonDocument docResp;
    docResp.setObject(jsonResp);

    QHttpServerResponse httpResp(docResp.toJson(), QHttpServerResponse::StatusCode::Ok);
    httpResp.setHeader("Content-Type", "application/json; charset=utf-8");
    return httpResp;
}

QHttpServerResponse HttpServer::userVideoList(const QHttpServerRequest &req)
{
    // 1. 获取到请求中的数据
    QJsonDocument docReq = QJsonDocument::fromJson(req.body());
    const QJsonObject& jsonReq = docReq.object();
    LOG() << "[userVideoList]收到userVideoList请求, requestId = " << jsonReq["requestId"].toString();

    // 2. 构造响应体
    QJsonObject jsonResp;
    jsonResp["requestId"] = jsonReq["requestId"].toString();
    jsonResp["errorCode"] = 0;
    jsonResp["errorMsg"] = "";

    // 构造result部分
    int pageCount = jsonReq["pageCount"].toInt();
    QJsonObject resultJsonObj;
    resultJsonObj["totalCount"] = 100;

    int videoId = 50000;
    int userId = 20000;
    int resourceId = 50000;
    int fileId = 40000;
    QJsonArray videoLists;
    for (int i = 0; i < pageCount; i++)
    {
        QJsonObject videoJsonObj;
        videoJsonObj["videoId"] = QString::number(videoId++);
        videoJsonObj["userId"] = QString::number(userId++);
        videoJsonObj["userAvatarId"] = QString::number(resourceId++);
        videoJsonObj["nickname"] = "用户昵称";
        videoJsonObj["photoFileId"] = QString::number(resourceId++);
        videoJsonObj["videoFileId"] = QString::number(resourceId++);
        videoJsonObj["likeCount"] = 1234;
        videoJsonObj["playCount"] = 3456;
        videoJsonObj["videoSize"] = 10240;
        videoJsonObj["videoDesc"] = "【北京旅游攻略】一条视频告诉你去了北京该怎么玩"
                                    "一条视频告诉你去了北京该怎么玩一条视频告诉你去了北京该怎么玩"
                                    "一条视频告诉你去了北京该怎么玩一条视频告诉你去了北京该怎么玩"
                                    "一条视频告诉你去了北京该怎么玩一条视频告诉你去了北京该怎么玩"
                                    "一条视频告诉你去了北京该怎么玩一条视频告诉你去了北京该怎么玩"
                                    "一条视频告诉你去了北京该怎么玩一条视频告诉你去了北京该怎么玩"
                                    "一条视频告诉你去了北京该怎么玩~";
        videoJsonObj["videoTitle"] = "【北京旅游攻略】一条视频告诉你去了北京该怎么玩";
        videoJsonObj["videoDuration"] = 10;
        videoJsonObj["videoUpTime"] = "9-16 12:28:58";
        videoJsonObj["videoStatus"] = rand() % 4 + 1;
        videoJsonObj["checkerId"] = "1234";
        videoJsonObj["checkerName"] = "张三";
        videoJsonObj["checkerAvatar"] = "";
        videoLists.append(videoJsonObj);
    }
    resultJsonObj["videoList"] = videoLists;
    jsonResp["result"] = resultJsonObj;

    // 3. 返回响应
    QJsonDocument docResp;
    docResp.setObject(jsonResp);

    QHttpServerResponse httpResp(docResp.toJson(), QHttpServerResponse::StatusCode::Ok);
    httpResp.setHeader("Content-Type", "application/json; charset=utf-8");
    return httpResp;
}

QHttpServerResponse HttpServer::removeVideo(const QHttpServerRequest &req)
{
    // 1. 获取到请求中数据
    QJsonDocument docReq = QJsonDocument::fromJson(req.body());
    const QJsonObject& jsonReq = docReq.object();
    LOG() << "[removeVideo]收到removeVideo请求, requestId = " << jsonReq["requestId"].toString() << ", videoId = " << jsonReq["videoId"].toString();

    // 2. 构造响应体
    QJsonObject jsonResp;
    jsonResp["requestId"] = jsonReq["requestId"].toString();
    jsonResp["errorCode"] = 0;
    jsonResp["errorMsg"] = "";

    // 3. 返回响应
    QJsonDocument docResp;
    docResp.setObject(jsonResp);

    QHttpServerResponse httpResp(docResp.toJson(), QHttpServerResponse::StatusCode::Ok);
    httpResp.setHeader("Content-Type", "application/json; charset=utf-8");
    return httpResp;
}

QHttpServerResponse HttpServer::newAttention(const QHttpServerRequest &req)
{
    // 1. 获取到请求中数据
    QJsonDocument docReq = QJsonDocument::fromJson(req.body());
    const QJsonObject& jsonReq = docReq.object();
    LOG() << "[newAttention]收到newAttention请求, requestId = " << jsonReq["requestId"].toString() << ", userId = " << jsonReq["userId"].toString();

    // 2. 构造响应体
    QJsonObject jsonResp;
    jsonResp["requestId"] = jsonReq["requestId"].toString();
    jsonResp["errorCode"] = 0;
    jsonResp["errorMsg"] = "";

    // 3. 返回响应
    QJsonDocument docResp;
    docResp.setObject(jsonResp);

    QHttpServerResponse httpResp(docResp.toJson(), QHttpServerResponse::StatusCode::Ok);
    httpResp.setHeader("Content-Type", "application/json; charset=utf-8");
    return httpResp;
}

QHttpServerResponse HttpServer::delAttention(const QHttpServerRequest &req)
{
    // 1. 获取到请求中数据
    QJsonDocument docReq = QJsonDocument::fromJson(req.body());
    const QJsonObject& jsonReq = docReq.object();
    LOG() << "[delAttention]收到delAttention请求, requestId = " << jsonReq["requestId"].toString() << ", user = " << jsonReq["userId"].toString();

    // 2. 构造响应体
    QJsonObject jsonResp;
    jsonResp["requestId"] = jsonReq["requestId"].toString();
    jsonResp["errorCode"] = 0;
    jsonResp["errorMsg"] = "";

    // 3. 返回响应
    QJsonDocument docResp;
    docResp.setObject(jsonResp);

    QHttpServerResponse httpResp(docResp.toJson(), QHttpServerResponse::StatusCode::Ok);
    httpResp.setHeader("Content-Type", "application/json; charset=utf-8");
    return httpResp;
}

QHttpServerResponse HttpServer::getCode(const QHttpServerRequest &req)
{
    // 1. 获取到请求中数据
    QJsonDocument docReq = QJsonDocument::fromJson(req.body());
    const QJsonObject& jsonReq = docReq.object();
    LOG() << "[getCode]收到getCode请求, requestId = " << jsonReq["requestId"].toString();

    // 要发送验证码的邮箱
    QString email = jsonReq["email"].toString();
    LOG() << "给邮箱: " << email << "发送验证码 123456";

    // 2. 构造响应体
    QJsonObject jsonResp;
    jsonResp["requestId"] = jsonReq["requestId"].toString();
    jsonResp["errorCode"] = 0;
    jsonResp["errorMsg"] = "";

    QJsonObject authcodeIdJson;
    authcodeIdJson["codeId"] = "111111";
    jsonResp["result"] = authcodeIdJson;

    // 3. 返回响应
    QJsonDocument docResp;
    docResp.setObject(jsonResp);

    QHttpServerResponse httpResp(docResp.toJson(), QHttpServerResponse::StatusCode::Ok);
    httpResp.setHeader("Content-Type", "application/json; charset=utf-8");
    return httpResp;
}

QHttpServerResponse HttpServer::vcodeLogin(const QHttpServerRequest &req)
{
    // 1. 获取到请求中数据
    QJsonDocument docReq = QJsonDocument::fromJson(req.body());
    const QJsonObject& jsonReq = docReq.object();
    LOG() << "[vcodeLogin]收到vcodeLogin请求, requestId = " << jsonReq["requestId"].toString();

    // 要发送验证码的邮箱
    QString email = jsonReq["email"].toString();
    QString authcode = jsonReq["verifyCode"].toString();
    QString authcodeId = jsonReq["codeId"].toString();
    LOG() << "登录邮箱: " << email << " 验证码: " << authcode << " 验证码id: " << authcodeId;

    int errorCode = 0;
    QString errorMsg;
    if (email != "2579915079@qq.com")
    {
        errorCode = 600;
        errorMsg = "邮箱输入有误";
    }
    if (authcode != "123456")
    {
        errorCode = 601;
        errorMsg = "验证码输入有误";
    }
    if (authcodeId != "111111")
    {
        errorCode = 602;
        errorMsg = "验证码id输入有误";
    }

    // 2. 构造响应体
    QJsonObject jsonResp;
    jsonResp["requestId"] = jsonReq["requestId"].toString();
    jsonResp["errorCode"] = errorCode;
    jsonResp["errorMsg"] = errorMsg;

    QJsonObject authcodeIdJson;
    authcodeIdJson["codeId"] = "111111";
    jsonResp["result"] = authcodeIdJson;

    // 3. 返回响应
    QJsonDocument docResp;
    docResp.setObject(jsonResp);

    QHttpServerResponse httpResp(docResp.toJson(), QHttpServerResponse::StatusCode::Ok);
    httpResp.setHeader("Content-Type", "application/json; charset=utf-8");
    return httpResp;
}

QHttpServerResponse HttpServer::passwdLogin(const QHttpServerRequest &req)
{
    // 1. 获取到请求中数据
    QJsonDocument docReq = QJsonDocument::fromJson(req.body());
    const QJsonObject& jsonReq = docReq.object();
    LOG() << "[passwdLogin]收到passwdLogin请求, requestId = " << jsonReq["requestId"].toString();

    // 要发送验证码的手机号
    QString username = jsonReq["username"].toString();
    QString password = jsonReq["password"].toString();
    LOG() << "登录用户名或邮箱: " << username << "密码: " << password;

    int errorCode = 0;
    QString errorMsg;
    if (username != "2579915079@qq.com")
    {
        errorCode = 603;
        errorMsg = "用户名输入有误";
    }
    if (password != "hello12345")
    {
        errorCode = 604;
    }

    // 2. 构造响应体
    QJsonObject jsonResp;
    jsonResp["requestId"] = jsonReq["requestId"].toString();
    jsonResp["errorCode"] = errorCode;
    jsonResp["errorMsg"] = errorMsg;

    QJsonObject authcodeIdJson;
    authcodeIdJson["codeId"] = "111111";
    jsonResp["result"] = authcodeIdJson;

    // 3. 返回响应
    QJsonDocument docResp;
    docResp.setObject(jsonResp);

    QHttpServerResponse httpResp(docResp.toJson(), QHttpServerResponse::StatusCode::Ok);
    httpResp.setHeader("Content-Type", "application/json; charset=utf-8");
    return httpResp;
}

QHttpServerResponse HttpServer::sessionLogin(const QHttpServerRequest &req)
{
    // 1. 获取到请求中数据
    QJsonDocument docReq = QJsonDocument::fromJson(req.body());
    const QJsonObject& jsonReq = docReq.object();
    LOG() << "[sessionLogin]收到sessionLogin请求, requestId = " << jsonReq["requestId"].toString();
    LOG() << "sessionId = " << jsonReq["sessionId"].toString();

    // 2. 构造响应体
    QJsonObject jsonResp;
    jsonResp["requestId"] = jsonReq["requestId"].toString();
    jsonResp["errorCode"] = 0;
    jsonResp["errorMsg"] = "";
    QJsonObject resultJson;
    resultJson["isGuest"] = false;
    jsonReq["result"] = resultJson;

    QJsonObject authcodeIdJson;
    authcodeIdJson["codeId"] = "111111";
    jsonResp["result"] = authcodeIdJson;

    // 3. 返回响应
    QJsonDocument docResp;
    docResp.setObject(jsonResp);

    QHttpServerResponse httpResp(docResp.toJson(), QHttpServerResponse::StatusCode::Ok);
    httpResp.setHeader("Content-Type", "application/json; charset=utf-8");
    return httpResp;
}

QHttpServerResponse HttpServer::logout(const QHttpServerRequest &req)
{
    // 1. 获取到请求中数据
    QJsonDocument docReq = QJsonDocument::fromJson(req.body());
    const QJsonObject& jsonReq = docReq.object();
    LOG() << "[logout]收到logout请求, requestId = " << jsonReq["requestId"].toString();
    LOG() << "sessionId = " << jsonReq["sessionId"].toString();

    // 2. 构造响应体
    QJsonObject jsonResp;
    jsonResp["requestId"] = jsonReq["requestId"].toString();
    jsonResp["errorCode"] = 0;
    jsonResp["errorMsg"] = "";

    QJsonObject resultJson;
    resultJson["sessionId"] = jsonReq["sessionId"].toString();
    jsonReq["result"] = resultJson;

    // 3. 返回响应
    QJsonDocument docResp;
    docResp.setObject(jsonResp);

    QHttpServerResponse httpResp(docResp.toJson(), QHttpServerResponse::StatusCode::Ok);
    httpResp.setHeader("Content-Type", "application/json; charset=utf-8");
    return httpResp;
}

QHttpServerResponse HttpServer::setPassword(const QHttpServerRequest &req)
{
    // 1. 获取到请求中数据
    QJsonDocument docReq = QJsonDocument::fromJson(req.body());
    const QJsonObject& jsonReq = docReq.object();
    LOG() << "[setPassword]收到setPassword请求, requestId = " << jsonReq["requestId"].toString();
    LOG() << "password = " << jsonReq["password"].toString();

    // 2. 构造响应体
    QJsonObject jsonResp;
    jsonResp["requestId"] = jsonReq["requestId"].toString();
    jsonResp["errorCode"] = 0;
    jsonResp["errorMsg"] = "";

    // 3. 返回响应
    QJsonDocument docResp;
    docResp.setObject(jsonResp);

    QHttpServerResponse httpResp(docResp.toJson(), QHttpServerResponse::StatusCode::Ok);
    httpResp.setHeader("Content-Type", "application/json; charset=utf-8");
    return httpResp;
}

QHttpServerResponse HttpServer::setNickname(const QHttpServerRequest &req)
{
    // 1. 获取到请求中数据
    QJsonDocument docReq = QJsonDocument::fromJson(req.body());
    const QJsonObject& jsonReq = docReq.object();
    LOG() << "[setNickname]收到setNickname请求, requestId = " << jsonReq["requestId"].toString();
    LOG() << "nickname = " << jsonReq["nickname"].toString();

    // 2. 构造响应体
    QJsonObject jsonResp;
    jsonResp["requestId"] = jsonReq["requestId"].toString();
    jsonResp["errorCode"] = 0;
    jsonResp["errorMsg"] = "";

    // 3. 返回响应
    QJsonDocument docResp;
    docResp.setObject(jsonResp);

    QHttpServerResponse httpResp(docResp.toJson(), QHttpServerResponse::StatusCode::Ok);
    httpResp.setHeader("Content-Type", "application/json; charset=utf-8");
    return httpResp;
}

QHttpServerResponse HttpServer::newVideo(const QHttpServerRequest &req)
{
    // 1. 获取到请求中数据
    QJsonDocument docReq = QJsonDocument::fromJson(req.body());
    const QJsonObject& jsonReq = docReq.object();
    LOG() << "[newVideo]收到newVideo请求, requestId = " << jsonReq["requestId"].toString();

    // 解析上传视频信息
    QJsonObject videoInfo = jsonReq["videoInfo"].toObject();
    QString videoFileId = videoInfo["videoFileId"].toString();
    QString photoFileId = videoInfo["photoFileId"].toString();
    QString videoTitle = videoInfo["videoTitle"].toString();
    int videoType = videoInfo["videoType"].toInt();
    QString videoDesc = videoInfo["videoDesc"].toString();
    int64_t duration = videoInfo["duration"].toInteger();
    LOG() << "videoFileId = " << videoFileId;
    LOG() << "photoFileId = " << photoFileId;
    LOG() << "videoTitle = " << videoTitle;
    LOG() << "videoType = " << videoType;
    LOG() << "videoDesc = " << videoDesc;
    LOG() << "duration = " << duration;

    QJsonArray tagsArray = videoInfo["videoTag"].toArray();
    for (int i = 0; i < tagsArray.size(); i++)
    {
        int tagId = tagsArray[i].toInt();
        LOG() << "tagId" << i << " = " << tagId;
    }

    // 2. 构造响应体
    QJsonObject jsonResp;
    jsonResp["requestId"] = jsonReq["requestId"].toString();
    jsonResp["errorCode"] = 0;
    jsonResp["errorMsg"] = "";

    // 3. 返回响应
    QJsonDocument docResp;
    docResp.setObject(jsonResp);

    QHttpServerResponse httpResp(docResp.toJson(), QHttpServerResponse::StatusCode::Ok);
    httpResp.setHeader("Content-Type", "application/json; charset=utf-8");
    return httpResp;
}

QHttpServerResponse HttpServer::statusVideoList(const QHttpServerRequest &req)
{
    // 1. 获取到请求中的数据
    QJsonDocument docReq = QJsonDocument::fromJson(req.body());
    const QJsonObject& jsonReq = docReq.object();
    LOG() << "[statusVideoList]收到statusVideoList请求, requestId = " << jsonReq["requestId"].toString();

    int videoId = 70000;
    int userId = 70000;
    int resourceId = 70000;
    QJsonArray videoLists;
    int pageCount = jsonReq["pageCount"].toInt();
    for (int i = 0; i < pageCount; i++)
    {
        QJsonObject videoJsonObj;
        videoJsonObj["videoId"] = QString::number(videoId++);
        videoJsonObj["userId"] = QString::number(userId++);
        videoJsonObj["userAvatarId"] = QString::number(resourceId++);
        videoJsonObj["nickname"] = "王五";
        videoJsonObj["photoFileId"] = QString::number(resourceId++);
        videoJsonObj["videoFileId"] = QString::number(resourceId++);
        videoJsonObj["likeCount"] = 1234;
        videoJsonObj["playCount"] = 3456;
        videoJsonObj["videoSize"] = 10240;
        videoJsonObj["videoDesc"] = "【北京旅游攻略】一条视频告诉你去了北京该怎么玩"
                                    "一条视频告诉你去了北京该怎么玩一条视频告诉你去了北京该怎么玩"
                                    "一条视频告诉你去了北京该怎么玩一条视频告诉你去了北京该怎么玩"
                                    "一条视频告诉你去了北京该怎么玩一条视频告诉你去了北京该怎么玩"
                                    "一条视频告诉你去了北京该怎么玩一条视频告诉你去了北京该怎么玩"
                                    "一条视频告诉你去了北京该怎么玩一条视频告诉你去了北京该怎么玩"
                                    "一条视频告诉你去了北京该怎么玩~";
        videoJsonObj["videoTitle"] = "【北京旅游攻略】一条视频告诉你去了北京该怎么玩";
        videoJsonObj["videoDuration"] = 10;
        videoJsonObj["videoUpTime"] = "9-16 12:28:58";
        int videoStatus = jsonReq["videoStatus"].toInt();
        if (videoStatus == 0)
        {
            videoJsonObj["videoStatus"] = rand() % 4 + 1;
        }
        else
        {
            videoJsonObj["videoStatus"] = videoStatus;
        }
        videoJsonObj["checkerId"] = "1234";
        videoJsonObj["checkerName"] = "李四";
        videoJsonObj["checkerAvatar"] = "50000";

        videoLists.append(videoJsonObj);
    }

    // 2. 构造响应体
    QJsonObject jsonResp;
    jsonResp["requestId"] = jsonReq["requestId"].toString();
    jsonResp["errorCode"] = 0;
    jsonResp["errorMsg"] = "";

    QJsonObject resultJson;
    resultJson["videoList"] = videoLists;
    resultJson["totalCount"] = 200;
    jsonResp["result"] = resultJson;

    // 3. 返回响应
    QJsonDocument docResp;
    docResp.setObject(jsonResp);

    QHttpServerResponse httpResp(docResp.toJson(), QHttpServerResponse::StatusCode::Ok);
    httpResp.setHeader("Content-Type", "application/json; charset=utf-8");
    return httpResp;
}

QHttpServerResponse HttpServer::checkVideo(const QHttpServerRequest &req)
{
    // 1. 获取到请求中的数据
    QJsonDocument docReq = QJsonDocument::fromJson(req.body());
    const QJsonObject& jsonReq = docReq.object();
    LOG() << "[checkVideo]收到checkVideo请求, requestId = " << jsonReq["requestId"].toString();

    QString videoId = jsonReq["videoId"].toString();
    bool result = jsonReq["checkResult"].toBool();
    if (result)
    {
        LOG() << "视频" << videoId << "审核通过";
    }
    else
    {
        LOG() << "视频" << videoId << "审核驳回";
    }

    // 2. 构造响应体
    QJsonObject jsonResp;
    jsonResp["requestId"] = jsonReq["requestId"].toString();
    jsonResp["errorCode"] = 0;
    jsonResp["errorMsg"] = "";

    // 3. 返回响应
    QJsonDocument docResp;
    docResp.setObject(jsonResp);

    QHttpServerResponse httpResp(docResp.toJson(), QHttpServerResponse::StatusCode::Ok);
    httpResp.setHeader("Content-Type", "application/json; charset=utf-8");
    return httpResp;
}

QHttpServerResponse HttpServer::saleVideo(const QHttpServerRequest &req)
{
    // 1. 获取到请求中的数据
    QJsonDocument docReq = QJsonDocument::fromJson(req.body());
    const QJsonObject& jsonReq = docReq.object();
    LOG() << "[saleVideo]收到saleVideo请求, requestId = " << jsonReq["requestId"].toString();

    QString videoId = jsonReq["videoId"].toString();
    LOG() << "视频" << videoId << "上架";

    // 2. 构造响应体
    QJsonObject jsonResp;
    jsonResp["requestId"] = jsonReq["requestId"].toString();
    jsonResp["errorCode"] = 0;
    jsonResp["errorMsg"] = "";

    // 3. 返回响应
    QJsonDocument docResp;
    docResp.setObject(jsonResp);

    QHttpServerResponse httpResp(docResp.toJson(), QHttpServerResponse::StatusCode::Ok);
    httpResp.setHeader("Content-Type", "application/json; charset=utf-8");
    return httpResp;
}

QHttpServerResponse HttpServer::haltVideo(const QHttpServerRequest &req)
{
    // 1. 获取到请求中的数据
    QJsonDocument docReq = QJsonDocument::fromJson(req.body());
    const QJsonObject& jsonReq = docReq.object();
    LOG() << "[haltVideo]收到haltVideo请求, requestId = " << jsonReq["requestId"].toString();

    QString videoId = jsonReq["videoId"].toString();
    LOG() << "视频" << videoId << "上架";

    // 2. 构造响应体
    QJsonObject jsonResp;
    jsonResp["requestId"] = jsonReq["requestId"].toString();
    jsonResp["errorCode"] = 0;
    jsonResp["errorMsg"] = "";

    // 3. 返回响应
    QJsonDocument docResp;
    docResp.setObject(jsonResp);

    QHttpServerResponse httpResp(docResp.toJson(), QHttpServerResponse::StatusCode::Ok);
    httpResp.setHeader("Content-Type", "application/json; charset=utf-8");
    return httpResp;
}

QHttpServerResponse HttpServer::getAdminByEmail(const QHttpServerRequest &req)
{
    // 1. 获取到请求中的数据
    QJsonDocument docReq = QJsonDocument::fromJson(req.body());
    const QJsonObject& jsonReq = docReq.object();
    LOG() << "[getAdminByEmail]收到getAdminByEmail请求, requestId = " << jsonReq["requestId"].toString();

    QString email = jsonReq["email"].toString();
    LOG() << "管理员邮箱: " << email;

    // 2. 构造响应体
    QJsonObject jsonResp;
    jsonResp["requestId"] = jsonReq["requestId"].toString();
    jsonResp["errorCode"] = 0;
    jsonResp["errorMsg"] = "";

    // 构造管理员信息的userInfo json对象
    QJsonObject userInfo;
    userInfo["userId"] = QString::number(1234);
    userInfo["nickname"] = "王五";
    userInfo["roleType"] = 2;
    userInfo["phoneNumber"] = email;
    userInfo["userStatus"] = rand() % 2 + 1; // 状态：1表示启用 2表示禁用
    userInfo["userMemo"] = "视频审核管理员";

    QJsonObject resultJson;
    resultJson["userInfo"] = userInfo;
    jsonResp["result"] = resultJson;

    // 3. 返回响应
    QJsonDocument docResp;
    docResp.setObject(jsonResp);

    QHttpServerResponse httpResp(docResp.toJson(), QHttpServerResponse::StatusCode::Ok);
    httpResp.setHeader("Content-Type", "application/json; charset=utf-8");
    return httpResp;
}

QHttpServerResponse HttpServer::getAdminListByStatus(const QHttpServerRequest &req)
{
    // 1. 获取到请求中的数据
    QJsonDocument docReq = QJsonDocument::fromJson(req.body());
    const QJsonObject& jsonReq = docReq.object();
    LOG() << "[getAdminListByStatus]收到getAdminListByStatus请求, requestId = " << jsonReq["requestId"].toString();

    int adminStatus = jsonReq["userStatus"].toInt();
    if (adminStatus == 0)
    {
        LOG() << "获取所有管理员信息列表";
    }
    else if (adminStatus == 1)
    {
        LOG() << "获取启用管理员信息列表";
    }
    else
    {
        LOG() << "获取禁用管理员信息列表";
    }

    // 2. 构造响应体
    QJsonObject jsonResp;
    jsonResp["requestId"] = jsonReq["requestId"].toString();
    jsonResp["errorCode"] = 0;
    jsonResp["errorMsg"] = "";

    // 构造管理员信息的userInfo json对象
    int pageCount = jsonReq["pageCount"].toInt();
    QStringList nicknames = {"张三", "李四", "王五", "赵六", "田七"};
    QStringList remarks = {"视频审核", "运营人员1", "运营人员2"};
    QJsonArray userList;
    const QString email = "2579915079@qq.com";
    int adminId = 1234;
    for (int i = 0; i < pageCount; i++)
    {
        QJsonObject adminInfoJson;
        adminInfoJson["userId"] = QString::number(adminId++);
        adminInfoJson["nickname"] = nicknames[rand() % 5];
        adminInfoJson["roleType"] = 2;
        adminInfoJson["email"] = email;
        if (adminStatus == 0)
        {
            adminInfoJson["userStatus"] = rand() % 2 + 1; // 状态：1表示启用 2表示禁用
        }
        else
        {
            adminInfoJson["userStatus"] = adminStatus;
        }
        adminInfoJson["userMemo"] = remarks[rand() % 3];
        userList.append(adminInfoJson);
    }

    QJsonObject resultJson;
    resultJson["userList"] = userList;
    resultJson["totalCount"] = 200;
    jsonResp["result"] = resultJson;

    // 3. 返回响应
    QJsonDocument docResp;
    docResp.setObject(jsonResp);

    QHttpServerResponse httpResp(docResp.toJson(), QHttpServerResponse::StatusCode::Ok);
    httpResp.setHeader("Content-Type", "application/json; charset=utf-8");
    return httpResp;
}

QHttpServerResponse HttpServer::newAdministrator(const QHttpServerRequest &req)
{
    // 1. 获取到请求中的数据
    QJsonDocument docReq = QJsonDocument::fromJson(req.body());
    const QJsonObject& jsonReq = docReq.object();
    LOG() << "[newAdministrator]收到newAdministrator请求, requestId = " << jsonReq["requestId"].toString();

    QJsonObject adminJson = jsonReq["userInfo"].toObject();
    LOG() << "新增管理员信息: ";
    LOG() << "nickname = " << adminJson["nickname"].toString();
    if (roleType == 1)
    {
        LOG() << "管理员角色: 超级管理员";
    }
    else if (roleType == 2)
    {
        LOG() << "管理员角色: 平台管理员";
    }
    int adminStatus = adminJson["userStatus"].toInt();
    if (adminStatus == 1)
    {
        LOG() << "管理员状态: 启用";
    }
    else if (adminStatus == 2)
    {
        LOG() << "管理员状态: 禁用";
    }
    LOG() << "管理员备注: " << adminJson["userMemo"].toString();
    LOG() << "管理员邮箱: " << adminJson["email"].toString();

    // 2. 构造响应体
    QJsonObject jsonResp;
    jsonResp["requestId"] = jsonReq["requestId"].toString();
    jsonResp["errorCode"] = 0;
    jsonResp["errorMsg"] = "";

    QJsonObject resultJson;
    resultJson["userId"] = 23456;
    jsonResp["result"] = resultJson;

    // 3. 返回响应
    QJsonDocument docResp;
    docResp.setObject(jsonResp);

    QHttpServerResponse httpResp(docResp.toJson(), QHttpServerResponse::StatusCode::Ok);
    httpResp.setHeader("Content-Type", "application/json; charset=utf-8");
    return httpResp;
}

QHttpServerResponse HttpServer::setAdministrator(const QHttpServerRequest &req)
{
    // 1. 获取到请求中的数据
    QJsonDocument docReq = QJsonDocument::fromJson(req.body());
    const QJsonObject& jsonReq = docReq.object();
    LOG() << "[newAdministrator]收到newAdministrator请求, requestId = " << jsonReq["requestId"].toString();

    QJsonObject adminJson = jsonReq["userInfo"].toObject();
    LOG() << "新增管理员信息: ";
    LOG() << "编辑管理员id = " << adminJson["userId"].toString();
    LOG() << "nickname = " << adminJson["nickname"].toString();
    int adminStatus = adminJson["userStatus"].toInt();
    if (adminStatus == 1)
    {
        LOG() << "管理员状态: 启用";
    }
    else if (adminStatus == 2)
    {
        LOG() << "管理员状态: 禁用";
    }

    // 2. 构造响应体
    QJsonObject jsonResp;
    jsonResp["requestId"] = jsonReq["requestId"].toString();
    jsonResp["errorCode"] = 0;
    jsonResp["errorMsg"] = "";

    // 3. 返回响应
    QJsonDocument docResp;
    docResp.setObject(jsonResp);

    QHttpServerResponse httpResp(docResp.toJson(), QHttpServerResponse::StatusCode::Ok);
    httpResp.setHeader("Content-Type", "application/json; charset=utf-8");
    return httpResp;
}

QHttpServerResponse HttpServer::setStatus(const QHttpServerRequest &req)
{
    // 1. 获取到请求中的数据
    QJsonDocument docReq = QJsonDocument::fromJson(req.body());
    const QJsonObject& jsonReq = docReq.object();
    LOG() << "[setStatus]收到setStatus请求, requestId = " << jsonReq["requestId"].toString();

    QString userId = jsonReq["userId"].toString();
    int adminStatus = jsonReq["userStatus"].toInt();
    QString status = "启用";
    if (adminStatus == 2)
    {
        status = "禁用";
    }
    LOG() << "修改管理员id = " << userId << "的状态为" << status;

    // 2. 构造响应体
    QJsonObject jsonResp;
    jsonResp["requestId"] = jsonReq["requestId"].toString();
    jsonResp["errorCode"] = 0;
    jsonResp["errorMsg"] = "";

    // 3. 返回响应
    QJsonDocument docResp;
    docResp.setObject(jsonResp);

    QHttpServerResponse httpResp(docResp.toJson(), QHttpServerResponse::StatusCode::Ok);
    httpResp.setHeader("Content-Type", "application/json; charset=utf-8");
    return httpResp;
}

QHttpServerResponse HttpServer::delAdministrator(const QHttpServerRequest &req)
{
    // 1. 获取到请求中的数据
    QJsonDocument docReq = QJsonDocument::fromJson(req.body());
    const QJsonObject& jsonReq = docReq.object();
    LOG() << "[delAdministrator]收到delAdministrator请求, requestId = " << jsonReq["requestId"].toString();

    QString userId = jsonReq["userId"].toString();
    LOG() << "删除管理员id = " << userId << "成功!!!";

    // 2. 构造响应体
    QJsonObject jsonResp;
    jsonResp["requestId"] = jsonReq["requestId"].toString();
    jsonResp["errorCode"] = 0;
    jsonResp["errorMsg"] = "";

    // 3. 返回响应
    QJsonDocument docResp;
    docResp.setObject(jsonResp);

    QHttpServerResponse httpResp(docResp.toJson(), QHttpServerResponse::StatusCode::Ok);
    httpResp.setHeader("Content-Type", "application/json; charset=utf-8");
    return httpResp;
}
