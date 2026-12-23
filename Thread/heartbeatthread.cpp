#include "heartbeatthread.h"
#include <QDebug>
#include <string.h>

HeartBeatThread* HeartBeatThread::instance = nullptr;
QMutex HeartBeatThread::insMutex;

HeartBeatThread::HeartBeatThread()
{

}

bool HeartBeatThread::getIsRunning() const
{
    return isRunning;
}

void HeartBeatThread::setIsRunning(bool value)
{
    isRunning = value;
}

HeartBeatThread* HeartBeatThread::getInstance()
{
    QMutexLocker locker(&insMutex);
    if(instance == nullptr)
    {
        instance = new HeartBeatThread();
    }
    return instance;
}

void HeartBeatThread::setAccount(const char *account)
{
    QMutexLocker locker(&dataMutex);
    if(account)
    {
        memset(this->account, 0, ACCOUNT_LEN);
        strncpy(this->account, account, ACCOUNT_LEN-1);
    }
}

void HeartBeatThread::stopThread()
{
    QMutexLocker locker(&dataMutex);
    isRunning = false;
    waitCond.wakeOne();
}

void HeartBeatThread::run()
{
    WriteThread* wt = WriteThread::getInstance();

    while (isRunning)
    {
        {
            QMutexLocker locker(&dataMutex);
            waitCond.wait(&dataMutex, INTERVAL);
            if(!isRunning) break;
        }

        MsgHead head;
        memset(&head, 0, sizeof (MsgHead));
        head.cmd = REQ_HEARTBEAT;
        head.body_len = sizeof (HeartBeatReq);

        HeartBeatReq body;
        memset(&body, 0, sizeof (HeartBeatReq));

        {
            QMutexLocker locker(&dataMutex);
            strncpy(body.account, account, ACCOUNT_LEN-1);
        }

        if(strlen(body.account) > 0 && wt != nullptr)
        {
            wt->setData(head, &body);
            qDebug() << "心跳包发送:" << body.account;
        }
    }

    qDebug() << "心跳线程安全退出";
}
