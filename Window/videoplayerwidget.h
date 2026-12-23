#ifndef VIDEOPLAYERWIDGET_H
#define VIDEOPLAYERWIDGET_H

#include <QWidget>
#include <QObject>
#include <QPixmap>
#include <QString>
#include <QDebug>
#include "Thread/filesplitthread.h"
#include "Thread/videoplaythread.h"
#include "Thread/writethread.h"
#include "Thread/readthread.h"
#include <QDateTime>
#include <queue>
#include <QThread>
#include "sendimgtask.h"
#include <unistd.h>
#include "Connect/socketconnect.h"
#include <QQueue>
#include <QMessageBox>
#include "Tools/CRC.h"

using namespace std;

namespace Ui {
class VideoPlayerWidget;
}

class VideoPlayerWidget : public QWidget
{
    Q_OBJECT

public:
    explicit VideoPlayerWidget(QWidget *parent = nullptr);
    ~VideoPlayerWidget();

    QString getVideoPath() const;
    void setVideoPath(const QString &value);

    void videoInitial(QString path);
    void openVideo(int frame);
    void stopVideoThread(); // 新增：安全停止

    QString account;
    void setVideoName(const QString &value);
    void addPath(QString path,int type);
    int getVideoWidth();
    int getVideoHeight();
    bool isEmpty();
    void endAllThread();

private slots:
    void on_playBtn_clicked();
    void ChangeData(int current,Mat frame);
    void on_horizontalSlider_sliderPressed();
    void on_horizontalSlider_sliderReleased();
    void on_captureBtn_clicked();
    void on_exitBtn_clicked();
    void playEndSlot();
    void on_rationcomboBox_currentIndexChanged(int index);

private:
    Ui::VideoPlayerWidget *ui;
    QString videoPath;
    FileSplitThread *spt;
    VideoPlayThread *videoPlayThread;
    WriteThread *wt;
    ReadThread *rt;
    QImage Img;
    SocketConnect *sc;
    QString videoName;

    bool m_isFirstPause;  // 首次打开暂停
    bool videoEnd;
    int count;
    double fps;           // 视频帧率
    int totalFrames;      // 总帧数
    bool m_isPlaying;  // <--- 就加这一行！
    double playSpeed;     // 新增：播放倍速（默认1.0）
    int totalSeconds;     // 新增：视频总秒数（默认10）

    // 新增：计算当前播放秒数
    int getCurrentSeconds();
protected:
    void paintEvent(QPaintEvent *e);
signals:
    void toVideoList();
};

#endif // VIDEOPLAYERWIDGET_H
