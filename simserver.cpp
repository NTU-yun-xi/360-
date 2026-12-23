#include "simserver.h"
#include "Thread/readthread.h"

SimServer* SimServer::ins = nullptr;

SimServer::SimServer(QObject *parent) : QObject(parent)
{}

SimServer* SimServer::instance()
{
    if(!ins) ins = new SimServer;
    return ins;
}

void SimServer::simulateRecvFileInfo(FILEINFO info)
{
    QString name = info.filename;
    int index = info.fileIndex;

    m_totalPack[name] = info.number;
    m_fileTotalSize[name] = info.length;

    // 写入数据缓冲区
    if (!m_fileBuffer.contains(name)) {
        m_fileBuffer[name].resize(info.length);
    }
    int offset = (index - 1) * FILE_CONTENT_LEN;
    memcpy(m_fileBuffer[name].data() + offset, info.content, info.fileLength);

    // ==============================================
    // 🔴 关键修复：只在【第一次】发送时丢包 2、5
    // 重传过来的包 一律不丢！
    // ==============================================
    if (!m_recvIndex[name].contains(index)) {
        if (index == 2 || index == 5) {
            qDebug() << "[模拟服务器] 第一次丢包！序号：" << index;
            m_recvIndex[name].append(-1); // 占个坑，不再丢第二次
            return;
        }
    }

    // 重传的包 直接记录
    if (!m_recvIndex[name].contains(index)) {
        m_recvIndex[name].append(index);
    }

    qDebug() << "[模拟服务器] 收到分片：" << name << " 序号：" << index;
}

void SimServer::simulateRecvFileEnd(FILEEND end)
{
    QString name = end.filename;
    qDebug() << "\n==== [模拟服务器] 收到上传结束包 ==== " << name;

    int total = m_totalPack.value(name);
    QList<int> recv = m_recvIndex.value(name);
    QList<int> lose;

    for (int i = 1; i <= total; i++) {
        if (!recv.contains(i)) {
            lose << i;
        }
    }

    if (lose.isEmpty()) {
        qDebug() << "[模拟服务器] ✅ 全部收齐，开始拼接图片并显示！";
        mergeAndShowImage(name);

        FILESUCCESS suc;
        strncpy(suc.filename, name.toUtf8(), FILE_NAME_LEN);
        emit ReadThread::getInstance()->fileSuccessSignal(&suc);
    } else {
        qDebug() << "[模拟服务器] ⚠️ 丢包：" << lose;
        FILECHECK check;
        strncpy(check.filename, name.toUtf8(), FILE_NAME_LEN);
        memset(check.arr, 0, sizeof(check.arr));
        for (int i = 0; i < lose.size() && i < FILE_LOSE_NUM; i++) {
            check.arr[i] = lose[i];
        }
        emit ReadThread::getInstance()->fileLoseSignal(&check);
    }
}

void SimServer::mergeAndShowImage(QString filename)
{
    QByteArray& buf = m_fileBuffer[filename];
    if (buf.isEmpty()) {
        qDebug() << "[错误] 图片数据为空";
        return;
    }

    vector<uchar> data(buf.begin(), buf.end());
    Mat img = imdecode(data, IMREAD_COLOR);

    if (img.empty()) {
        qDebug() << "[错误] 图片解码失败！";
        return;
    }

    qDebug() << "[服务器] 🎉 拼接完成，显示图片：" << filename;
    imshow("【服务器接收】拼接完成的图片", img);
    waitKey(0); // 窗口不闪退
}
