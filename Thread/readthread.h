//读数据线程
#ifndef READTHREAD_H
#define READTHREAD_H

#include <sys/socket.h>
#include <QObject>
#include <QThread>
#include <QMutex>
#include <unistd.h>
#include <QDebug>
#include "Connect/protocol.h"
#include "Tools/CRC.h"

class ReadThread: public QThread
{
    Q_OBJECT
public:
    static ReadThread* getInstance();

    int getSocketfd() const;
    void setSocketfd(int value);

    // 终止线程运行
    void stopThread();

protected:
    void run() override;

private:
    ReadThread();
    static ReadThread* readThread_ins;
    static QMutex insMutex;       // 单例初始化锁
    mutable QMutex socketMutex;   // socketfd 读写锁
    int socketfd = -1;
    bool isRunning = true;        // 线程运行标志

    // 读取完整帧（防止粘包/半包）
    bool readFullFrame(char* outBuf, int frameLen);

    // 协议结构体
    MsgHead head;                   // 标准协议头
    LoginResp loginResp;            // 登录响应
    RegisterResp registResp;        // 注册响应
    VerifyCodeResp verifyCodeResp;  // 验证码响应
    ExitResp exitResp;            // 退出响应

    // 协议结构体 - 视频模块
    UploadVideoInfoResp videoUploadResp;    // 视频信息上传响应
    VIDEO_INFO_RESP videoSearchRes;         // 视频列表单条响应
    VIDEO_LIST_END videoListEndResp;        // 视频列表结束响应
    VIDEO_RESEND_RESP videoResendResp;      // 视频补发响应
    GetPlayRecordResp playRecordResp;       // 获取播放记录响应
    UploadPlayRecordResp uploadPlayRecordResp; // 上传播放记录响应

    // 协议结构体 - 文件传输模块
    FILECHECK fileCheck;          // 新增：丢包响应结构体
    FILESUCCESS fileSuccess;      // 新增：拼接成功响应结构体


    // 协议结构体 - 特征图模块
    GetImageListResp imageListResp;         // 图片列表单条响应
    IMAGE_LIST_END imageListEndResp;        // 图片列表结束响应
    IMAGE_RESEND_RESP imageResendResp;      // 图片补发响应

signals:
    // 基础模块信号
    void login_Request_Result(int errCode, QString UserName, QString uid);
    void regist_Request_Result(int errCode);
    void phone_code_Response(int result_code);
    void exit_Request_Result(int errCode);   // 退出响应信号

    // 视频模块信号
    void videoRecordInfoRes(int errCode);   // 视频信息上传结果
    void videoSearchResSign(VIDEO_INFO_RESP* videosearInfo);    // 视频列表单条
    void videoListEndSignal(int errCode);                   // 视频列表结束
    void videoResendSignal(VIDEO_RESEND_RESP* resp);    // 视频补发
    void getPlayRecordResSign(GetPlayRecordResp* resp);     // 获取播放记录结果
    void uploadPlayRecordResSign(int errCode);              // 上传播放记录结果

    // 文件传输模块信号
    void fileLoseSignal(FILECHECK* fileCheck); // 丢包重传信号
    void fileSuccessSignal(FILESUCCESS* fileSuccess); // 拼接成功信号

    // 特征图模块信号
    void imageListSignal(GetImageListResp* resp);       // 图片列表单条
    void imageResendSignal(IMAGE_RESEND_RESP* resp);   // 图片补发
    void imageListEndSignal(int errCode);              // 图片列表结束

    // 通用信号
    void threadError(QString errMsg); // 线程错误信号

    void image_Upload_Result(int errCode);
};

#endif // READTHREAD_H
