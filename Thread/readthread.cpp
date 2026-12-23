#include "readthread.h"
#include <string.h>
#include <errno.h>

ReadThread* ReadThread::readThread_ins = nullptr;
QMutex ReadThread::insMutex;

ReadThread::ReadThread()
{
    // 基础模块初始化
    memset(&head, 0, sizeof(MsgHead));
    memset(&loginResp, 0, sizeof(LoginResp));
    memset(&registResp, 0, sizeof(RegisterResp));
    memset(&verifyCodeResp, 0, sizeof(VerifyCodeResp));
    memset(&exitResp, 0, sizeof(ExitResp));

    // 视频模块初始化
    memset(&videoUploadResp, 0, sizeof(UploadVideoInfoResp));
    memset(&videoSearchRes, 0, sizeof(VIDEO_INFO_RESP));
    memset(&videoListEndResp, 0, sizeof(VIDEO_LIST_END));
    memset(&videoResendResp, 0, sizeof(VIDEO_RESEND_RESP));
    memset(&playRecordResp, 0, sizeof(GetPlayRecordResp));
    memset(&uploadPlayRecordResp, 0, sizeof(UploadPlayRecordResp));

    // 文件传输模块初始化
    memset(&fileCheck, 0, sizeof(FILECHECK));
    memset(&fileSuccess, 0, sizeof(FILESUCCESS));

    // 特征图模块初始化
    memset(&imageListResp, 0, sizeof(GetImageListResp));
    memset(&imageResendResp, 0, sizeof(IMAGE_RESEND_RESP));
    memset(&imageListEndResp, 0, sizeof(IMAGE_LIST_END));
}

bool ReadThread::readFullFrame(char *outBuf, int frameLen)
{
    int fd = getSocketfd();
    int readed = 0;

    while (readed < frameLen)
    {
        ssize_t r = read(fd, outBuf + readed, frameLen - readed);
        if (r <= 0) return false;
        readed += r;
    }
    return true;
}

ReadThread *ReadThread::getInstance()
{
    QMutexLocker locker(&insMutex); // 单例线程安全
    if (readThread_ins == nullptr)
    {
        readThread_ins = new ReadThread;
    }
    return readThread_ins;
}

int ReadThread::getSocketfd() const
{
    QMutexLocker locker(&socketMutex);
    return socketfd;
}

void ReadThread::setSocketfd(int value)
{
    QMutexLocker locker(&socketMutex);
    socketfd = value;
}

void ReadThread::stopThread()
{
    QMutexLocker locker(&socketMutex);
    isRunning = false;
    // 唤醒阻塞的read操作（关闭socket或发送空数据）
    if (socketfd >= 0)
    {
        shutdown(socketfd, SHUT_RD);
    }
}

void ReadThread::run()
{
    while (isRunning)
    {
        int fd = getSocketfd();
        if (fd < 0)
        {
            msleep(100); // socket未初始化，短暂休眠
            continue;
        }

        // ===================== 1. 读取协议头 =====================
        if (!readFullFrame((char*)&head, sizeof(MsgHead)))
        {
            if (isRunning) emit threadError("读取协议头失败");
            msleep(10);
            continue;
        }

        // ===================== 2. 读取协议体 =====================
        int bodyLen = head.body_len;
        unsigned char bodyBuf[4096] = {0};

        if (bodyLen > 0 && !readFullFrame((char*)bodyBuf, bodyLen))
        {
            emit threadError("读取协议体失败");
            continue;
        }
        // ===================== 3. CRC32 校验 =====================
        // 计算范围：协议头(排除自身CRC字段) + 协议体
        int calcDataLen = sizeof(MsgHead) - sizeof(head.crc32) + bodyLen;
        unsigned int calcCrc = CRC32::crc32((unsigned char*)&head, calcDataLen);
        // 对比协议头中的 CRC
        if (calcCrc != head.crc32)
        {
            qDebug() << "CRC32 校验失败！本地计算：" << calcCrc << " 收到：" << head.crc32;
            emit threadError("数据包 CRC 校验错误，已丢弃");
            continue;
        }
        qDebug() << "CRC32 校验通过 cmd=" << head.cmd;

        // 按功能号处理响应
        switch (head.cmd)
        {
        // ===================== 基础模块 =====================
        case RESP_LOGIN: // 登录响应
            memcpy(&loginResp, bodyBuf, sizeof(LoginResp));
            emit login_Request_Result(loginResp.errCode, QString(loginResp.username), "");
            break;
        case RESP_REGISTER: // 注册响应
            memcpy(&registResp, bodyBuf, sizeof(RegisterResp));
            emit regist_Request_Result(registResp.errCode);
            break;
        case RESP_VERIFY_CODE:  // 验证码响应
            memcpy(&verifyCodeResp, bodyBuf, sizeof(VerifyCodeResp));
            emit phone_code_Response(verifyCodeResp.errCode);
            break;
        case RESP_EXIT: // 退出响应
            memcpy(&exitResp, bodyBuf, sizeof(ExitResp));
            emit exit_Request_Result(exitResp.errCode);
            break;
        // ===================== 视频模块 =====================
        case RESP_UPLOAD_VIDEO_INFO: // 视频信息上传响应
            memcpy(&videoUploadResp, bodyBuf, sizeof(UploadVideoInfoResp));
            emit videoRecordInfoRes(videoUploadResp.errCode);
            break;
        case RESP_GET_VIDEO_LIST: // 视频列表单条响应
            memcpy(&videoSearchRes, bodyBuf, sizeof(VIDEO_INFO_RESP));
            emit videoSearchResSign(&videoSearchRes);
            break;
        case RESP_GET_VIDEO_LIST_END: // 视频列表结束响应
            memcpy(&videoListEndResp, bodyBuf, sizeof(VIDEO_LIST_END));
            emit videoListEndSignal(videoListEndResp.errCode);
            break;
        case RESP_RESEND_VIDEO_INFO:    // 视频补发响应
            memcpy(&videoResendResp, bodyBuf, sizeof(VIDEO_RESEND_RESP));
            emit videoResendSignal(&videoResendResp);
            break;
        case RESP_GET_PLAY_RECORD: // 获取播放记录响应
            memcpy(&playRecordResp, bodyBuf, sizeof(GetPlayRecordResp));
            emit getPlayRecordResSign(&playRecordResp);
            break;
        case RESP_UPLOAD_PLAY_RECORD: // 上传播放记录响应
            memcpy(&uploadPlayRecordResp, bodyBuf, sizeof(UploadPlayRecordResp));
            emit uploadPlayRecordResSign(uploadPlayRecordResp.errCode);
            break;
        // ===================== 特征图模块 =====================
        case RESP_GET_IMAGE_LIST:// 图片列表单条响应
            memcpy(&imageListResp, bodyBuf, sizeof(GetImageListResp));
            emit imageListSignal(&imageListResp);
            break;
        case RESP_GET_IMAGE_LIST_END:   // 图片列表结束响应
            memcpy(&imageListEndResp, bodyBuf, sizeof(IMAGE_LIST_END));
            emit imageListEndSignal(imageListEndResp.errCode);
            break;
        case RESP_RESEND_IMAGE_INFO:    // 图片补发响应
            memcpy(&imageResendResp, bodyBuf, sizeof(IMAGE_RESEND_RESP));
            emit imageResendSignal(&imageResendResp);
            break;
        // ===================== 文件传输模块 =====================
        case RESP_LOSE_FILEINFO:    // 丢包响应
            memcpy(&fileCheck, bodyBuf, sizeof(FILECHECK));
            emit fileLoseSignal(&fileCheck);
            break;
        case RESP_FILEINFO_SUCCESS: // 拼接成功响应
            memcpy(&fileSuccess, bodyBuf, sizeof(FILESUCCESS));
            emit fileSuccessSignal(&fileSuccess);
            break;
        default:
            qDebug() << "未定义命令:" << head.cmd;
            break;
        }
    }
    qDebug() << "读线程退出";
}
