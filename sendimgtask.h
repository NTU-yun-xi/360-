#ifndef SENDIMGTASK_H
#define SENDIMGTASK_H

#include <QObject>
#include <QRunnable>
#include <QDebug>
#include <QThread>
#include <queue>
#include <unistd.h>
#include <QMutex>
#include <QMutexLocker>
#include "Thread/writethread.h"
#include "Connect/protocol.h"
#include "Tools/CRC.h"
#include "Connect/socketconnect.h"
using namespace std;

class SendImgTask : public QObject, public QRunnable
{
    Q_OBJECT
public:
    explicit SendImgTask(FILEINFO pack,QObject *parent = nullptr);

private:
    int socketfd;
    MsgHead head;
    FILEINFO filePack;
    QMutex mutex;

    SocketConnect *sc;
    WriteThread *wt;
protected:
    void run() override;
signals:

public slots:
};

#endif // SENDIMGTASK_H
