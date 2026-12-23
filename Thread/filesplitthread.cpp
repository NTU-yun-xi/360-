#include "filesplitthread.h"
#include "Thread/readthread.h"
#include "Tools/CRC.h"
#include <fcntl.h>
#include <unistd.h>
#include <QCoreApplication>

FileSplitThread::FileSplitThread()
{
    qDebug() << "【文件拆分线程】初始化成功！";
    isRun = false;
    isOver = false;
    canContinue = true;
    wt = WriteThread::getInstance();
    pool.setMaxThreadCount(10);

    connect(ReadThread::getInstance(), &ReadThread::fileLoseSignal,
            this, &FileSplitThread::onFileLose);
    connect(ReadThread::getInstance(), &ReadThread::fileSuccessSignal,
            this, &FileSplitThread::onFileSuccess);
}

// 外部调用：只传 相对目录(screenshot_auto) + 文件名(xxx.jpg)
void FileSplitThread::enqueToQueue(QString relative_dir, QString file_name, int pictype)
{
    m_relativeDirQueue.enqueue(relative_dir);
    m_fileNameQueue.enqueue(file_name);
    m_picTypeQueue.enqueue(pictype);
    qDebug() << "【入队】目录：" << relative_dir << " 文件名：" << file_name;
}

// 丢包重传：本地路径严格按你给的规则拼接
void FileSplitThread::imageBackDeal(FILECHECK *fileCheck, QString client_path, QString file_name)
{
    // ===================== 【完整路径】 =====================
    QString fullPath = QCoreApplication::applicationDirPath() + "/"
                      + client_path + "/" + file_name;

    int fd = open(fullPath.toUtf8(), O_RDONLY);
    if(fd == -1) {
        qDebug() << "打开失败：" << fullPath;
        return;
    }

    for (int i=0; i<fileCheck->count && i<FILE_LOSE_NUM; i++) {
        int idx = fileCheck->arr[i];
        if(idx < 0) continue;

        lseek(fd, (qint64)idx * FILE_CONTENT_LEN, SEEK_SET);
        char data[FILE_CONTENT_LEN] = {0};
        int readLen = read(fd, data, FILE_CONTENT_LEN);

        FILEINFO info;
        memset(&info, 0, sizeof(info));

        // ===================== 【协议严格正确】 =====================
        strncpy(info.filename, file_name.toUtf8(), FILE_NAME_LEN);       // 仅文件名
        strncpy(info.client_path, client_path.toUtf8(), PATH_LEN);       // 仅文件夹
        // ============================================================

        info.fileIndex = idx;
        info.fileLength = readLen;
        memcpy(info.content, data, readLen);

        qDebug() << "【重传分片】序号：" << info.fileIndex;
        SendImgTask *task = new SendImgTask(info);
        task->setAutoDelete(true);
        pool.start(task);
    }

    pool.waitForDone();
    close(fd);

    memset(&fileEnd, 0, sizeof(fileEnd));
    strncpy(fileEnd.filename, file_name.toUtf8(), FILE_NAME_LEN);
    memcpy(fileEnd.account, account.toUtf8(), qMin(account.size(), (int)sizeof(fileEnd.account)));

    head.cmd = REQ_FILEINFO_SEND_OVER;
    head.body_len = sizeof(FILEEND);
    head.crc32 = CRC32::crc32((const unsigned char*)&fileEnd, sizeof(FILEEND));
    wt->setData(head, &fileEnd);
}

void FileSplitThread::run()
{
    while (!isOver) {
        msleep(5);
        if (m_relativeDirQueue.isEmpty() || m_fileNameQueue.isEmpty() || !canContinue)
            continue;

        canContinue = false;

        QString relativeDir = m_relativeDirQueue.front();
        QString fileName    = m_fileNameQueue.front();

        // ===================== 【你指定的完整路径】 =====================
        QString fullPath = QCoreApplication::applicationDirPath() + "/"
                          + relativeDir + "/" + fileName;

        QFileInfo info(fullPath);
        if (!info.exists()) {
            qDebug() << "文件不存在：" << fullPath;
            canContinue = true;
            continue;
        }

        qint64 totalSize = info.size();
        int totalPack = (totalSize + FILE_CONTENT_LEN - 1) / FILE_CONTENT_LEN;
        int fd = open(fullPath.toUtf8(), O_RDONLY);
        if (fd < 0) {
            canContinue = true;
            continue;
        }

        for (int i = 0; i < totalPack; ++i) {
            char data[FILE_CONTENT_LEN] = {0};
            lseek(fd, (qint64)i * FILE_CONTENT_LEN, SEEK_SET);
            int len = read(fd, data, FILE_CONTENT_LEN);
            if (len <= 0) break;

            FILEINFO pack;
            memset(&pack, 0, sizeof(pack));

            // ===================== 【协议绝对正确】 =====================
            strncpy(pack.filename, fileName.toUtf8(), FILE_NAME_LEN);      // 仅文件名
            strncpy(pack.client_path, relativeDir.toUtf8(), PATH_LEN);    // 仅文件夹
            // ============================================================

            memcpy(pack.account, account.toUtf8(), qMin(account.size(), (int)sizeof(pack.account)));
            pack.number = totalPack;
            pack.length = totalSize;
            pack.fileIndex = i;
            pack.fileLength = len;
            memcpy(pack.content, data, len);

            qDebug() << "【发送分片】序号：" << pack.fileIndex;
            qDebug() << "pack.length : " << pack.length;
            qDebug() << "pack.number : " << pack.number;
            qDebug() << "pack.account : " << pack.account;
            qDebug() << "pack.filename : " << pack.filename;
            qDebug() << "pack.fileLength : " << pack.fileLength;
            qDebug() << "pack.client_path : " << pack.client_path;
            SendImgTask *task = new SendImgTask(pack);
            task->setAutoDelete(true);
            pool.start(task);
        }

        pool.waitForDone();
        close(fd);

        memset(&fileEnd, 0, sizeof(fileEnd));
        strncpy(fileEnd.filename, fileName.toUtf8(), FILE_NAME_LEN);
        memcpy(fileEnd.account, account.toUtf8(), qMin(account.size(), (int)sizeof(fileEnd.account)));

        head.cmd = REQ_FILEINFO_SEND_OVER;
        head.body_len = sizeof(FILEEND);
        head.crc32 = CRC32::crc32((const unsigned char*)&fileEnd, sizeof(FILEEND));
        wt->setData(head, &fileEnd);

        qDebug() << "【上传完成】" << fileName;
    }
}

void FileSplitThread::onFileLose(FILECHECK *fileCheck)
{
    if (m_relativeDirQueue.isEmpty() || m_fileNameQueue.isEmpty()) return;
    QString dir  = m_relativeDirQueue.front();
    QString name = m_fileNameQueue.front();
    imageBackDeal(fileCheck, dir, name);
}

void FileSplitThread::onFileSuccess(FILESUCCESS *fileSuccess)
{
    dequeLastest();
    canContinue = true;
}

void FileSplitThread::dequeLastest()
{
    if (!m_relativeDirQueue.isEmpty()) m_relativeDirQueue.dequeue();
    if (!m_fileNameQueue.isEmpty())    m_fileNameQueue.dequeue();
    if (!m_picTypeQueue.isEmpty())     m_picTypeQueue.dequeue();
}

int FileSplitThread::getFirstType()
{
    return m_picTypeQueue.isEmpty() ? -1 : m_picTypeQueue.front();
}

bool FileSplitThread::ifpicPathQueueEmpty()
{
    return m_relativeDirQueue.isEmpty();
}

QString FileSplitThread::getAccount() const
{
    return account;
}

void FileSplitThread::setAccount(const QString &value)
{
    account = value;
}

void FileSplitThread::setCanContinue(bool value)
{
    canContinue = value;
}
