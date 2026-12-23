#ifndef HEARTBEATTHREAD_H
#define HEARTBEATTHREAD_H

#include <QObject>
#include <QThread>
#include <QWaitCondition>
#include "Connect/protocol.h"
#include "Thread/writethread.h"

class HeartBeatThread : public QThread
{
    Q_OBJECT
public:
    static HeartBeatThread* getInstance();

    void setAccount(const char* account);

    void stopThread();

    bool getIsRunning() const;
    void setIsRunning(bool value);

protected:
    void run() override;

private:
    HeartBeatThread();
    ~HeartBeatThread() = default;

    // 禁用拷贝构造和赋值
    HeartBeatThread(const HeartBeatThread&) = delete;
    HeartBeatThread& operator=(const HeartBeatThread&) = delete;

    static HeartBeatThread* instance;
    static QMutex insMutex;       // 单例初始化锁

    QMutex dataMutex;             // 数据保护锁
    QWaitCondition waitCond;      // 等待条件变量
    bool isRunning = true;        // 线程运行标志
    char account[ACCOUNT_LEN] = {0}; // 登录账号（手机号）
    const int INTERVAL = 3 * 60 * 1000; // 心跳间隔：3分钟（毫秒）
};

#endif // HEARTBEATTHREAD_H
