#include "sendimgtask.h"
//#include "simserver.h"

SendImgTask::SendImgTask(FILEINFO pack,QObject *parent) : QObject(parent)
{
    memset(&filePack, 0, sizeof (FILEINFO));
    memset(&head, 0, sizeof (MsgHead));

    memcpy(&filePack, &pack, sizeof (FILEINFO));

    sc = SocketConnect::getInstance();
    wt = WriteThread::getInstance();
    socketfd = sc->getSocketfd();
}

void SendImgTask::run()
{
    if(filePack.fileLength <= 0 || socketfd < 0)
    {
        return;
    }

    head.cmd = REQ_UPLOAD_FILEINFO;
    head.body_len = sizeof (FILEINFO);

    unsigned int crc = CRC32::crc32(
                (const unsigned char*)&filePack,
                sizeof (FILEINFO)
    );

    this->head.crc32 = crc;

    this->wt->setData(head, &filePack);

    //SimServer::instance()->simulateRecvFileInfo(filePack);
}
