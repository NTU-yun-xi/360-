#ifndef SIMSERVER_H
#define SIMSERVER_H

#include <QObject>
#include <QDebug>
#include <QMap>
#include <QList>
#include <QByteArray>
#include "Connect/protocol.h"
#include "Tools/CRC.h"
#include <opencv2/opencv.hpp>   // OpenCV
using namespace cv;

class SimServer : public QObject
{
    Q_OBJECT
public:
    static SimServer* instance();

    void simulateRecvFileInfo(FILEINFO info);
    void simulateRecvFileEnd(FILEEND end);

private:
    explicit SimServer(QObject *parent = nullptr);
    static SimServer* ins;

    // 服务器缓存
    QMap<QString, QList<int>>          m_recvIndex;
    QMap<QString, int>                 m_totalPack;
    QMap<QString, int>                 m_fileTotalSize;
    QMap<QString, QByteArray>          m_fileBuffer;  // 图片完整数据

    void mergeAndShowImage(QString filename);  // 拼接+显示
};

#endif // SIMSERVER_H
