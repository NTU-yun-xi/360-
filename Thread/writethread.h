//写线程单例类封装
#ifndef WRITETHREAD_H
#define WRITETHREAD_H

#include <QObject>
#include <QThread>
#include <QMutex>
#include <QWaitCondition>
#include <QQueue>
#include <QByteArray>
#include <unistd.h>
#include <QDebug>
#include "Connect/protocol.h"

class WriteThread:public QThread
{
    Q_OBJECT
public:
    static WriteThread* getInstance();

    int getSocketfd() const;
    void setSocketfd(int value);

    // 线程安全设置发送数据（支持任意协议结构体）
    void setData(const MsgHead& head, const void* body);

    // 终止线程
    void stopThread();

protected:
    void run() override;

private:
    WriteThread();
    static WriteThread* writeThread_ins;
    static QMutex insMutex;       // 单例初始化锁
    mutable QMutex dataMutex;     // 数据缓冲区锁
    QWaitCondition dataCond;      // 数据就绪条件变量

    int socketfd = -1;
    bool isRunning = true;
    QQueue<QByteArray> sendQueue;
};

#endif // WRITETHREAD_H
