#include "writethread.h"
#include <string.h>
#include <errno.h>

WriteThread* WriteThread::writeThread_ins = nullptr;
QMutex WriteThread::insMutex;

WriteThread::WriteThread()
{
}

WriteThread *WriteThread::getInstance()
{
    QMutexLocker locker(&insMutex);
    if (writeThread_ins == nullptr)
    {
        writeThread_ins = new WriteThread;
    }
    return writeThread_ins;
}

int WriteThread::getSocketfd() const
{
    QMutexLocker locker(&dataMutex);
    return socketfd;
}

void WriteThread::setSocketfd(int value)
{
    QMutexLocker locker(&dataMutex);
    socketfd = value;
}

void WriteThread::setData(const MsgHead& head, const void* body)
{
    QMutexLocker locker(&dataMutex);
    if (!isRunning)
    {
        qWarning() << "写线程已停止，无法设置数据";
        return;
    }

    // 组包
    QByteArray buf;
    buf.append((const char*)&head, sizeof(MsgHead));
    if (body != nullptr && head.body_len > 0) {
        buf.append((const char*)body, head.body_len);
    }

    // 加入队列，不会覆盖！
    sendQueue.enqueue(buf);

    dataCond.wakeOne();
}

void WriteThread::stopThread()
{
    QMutexLocker locker(&dataMutex);
    isRunning = false;
    dataCond.wakeOne();
}

void WriteThread::run()
{
    while (isRunning)
    {
        QMutexLocker locker(&dataMutex);
        while (isRunning && sendQueue.isEmpty())
        {
            dataCond.wait(&dataMutex);
        }

        if (!isRunning) break;
        if (socketfd < 0) {
            sendQueue.clear();
            continue;
        }

        // 从队列取出一个包
        QByteArray data = sendQueue.dequeue();
        int fd = socketfd;
        locker.unlock();

        // 发送
        if (fd >= 0 && !data.isEmpty()) {
            ssize_t res = write(fd, data.constData(), data.size());
            //qDebug() << "写线程发送：fd=" << fd << " 长度=" << data.size();
            if (res < 0) {
                qDebug() << "发送失败：" << strerror(errno);
            }
        }
    }
}
