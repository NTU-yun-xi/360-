#ifndef FILESPLITTHREAD_H
#define FILESPLITTHREAD_H

#include <QThread>
#include <QObject>
#include <QQueue>
#include <QFileInfo>
#include <QThreadPool>
#include "Connect/protocol.h"
#include "sendimgtask.h"
#include "Thread/writethread.h"
#include "Tools/CRC.h"

class FileSplitThread : public QThread
{
    Q_OBJECT
public:
    FileSplitThread();

    void setCanContinue(bool value);
    void imageBackDeal(FILECHECK* fileCheck, QString client_path, QString file_name);

    void enqueToQueue(QString relative_dir, QString file_name, int pictype);
    void dequeLastest();
    int getFirstType();
    bool ifpicPathQueueEmpty();

    QString getAccount() const;
    void setAccount(const QString &value);

private:
    QString account;

    QQueue<QString> m_relativeDirQueue;
    QQueue<QString> m_fileNameQueue;
    QQueue<int>     m_picTypeQueue;

    QThreadPool pool;
    bool isRun;
    bool isOver;
    bool canContinue;

    FILEEND fileEnd;
    MsgHead head;
    WriteThread *wt;

protected:
    void run() override;

private slots:
    void onFileLose(FILECHECK* fileCheck);
    void onFileSuccess(FILESUCCESS* fileSuccess);
};

#endif // FILESPLITTHREAD_H
