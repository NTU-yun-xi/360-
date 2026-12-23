#ifndef SYSTEMMAINWIN_H
#define SYSTEMMAINWIN_H

#include <QWidget>
#include <QDesktopWidget>
#include <QSize>
#include <QDebug>
#include <QRect>
#include <QString>
#include <QListWidgetItem>
#include <QFileInfo>
#include <QDateTime>
#include <opencv2/opencv.hpp>
#include <QTimer>
#include "Thread/camerathread.h"
#include "Thread/readthread.h"
#include "Thread/writethread.h"
#include <QWheelEvent>
#include <QScrollBar>
#include "Tools/CRC.h"
#include "Connect/protocol.h"
#include <QMessageBox>
#include <QProcess>
#include <QMouseEvent>
#include <QSettings>
#include "Control/ipaddress.h"
#include "Thread/filesplitthread.h"
#include "Window/videoplayerwidget.h"
#include "Thread/birdviewsidethread.h"
#include "Window/bigpicwidget.h"
#include "Thread/heartbeatthread.h"

using namespace cv;

namespace Ui {
class SystemMainWin;
}

class SystemMainWin : public QWidget
{
    Q_OBJECT

public:
    explicit SystemMainWin(QWidget *parent = nullptr);
    ~SystemMainWin();

    QString getUserName() const;
    void setUserName(const QString &value);

    QString getUserAccount() const;
    void setUserAccount(const QString &value);

    CameraThread* cameThd;

    void VideoSearch();//搜索视频
    void searchPicture();

    void setListMode(int value);

private:
    Ui::SystemMainWin *ui;
    QString userName;
    QString userAccount;
    VideoPlayerWidget *player;//场景重现，视频列表
    IPAddress *ipAddressInput;

    QImage drivingImg;      //行车的QImage
    QImage reverserImg;     //倒车的QImage
    QImage birdImgLeft;     //鸟瞰360图
    QImage birdImgRight;    //鸟瞰摄像头图
    QTimer *timer1;         //定时器自动截取特征图片

    ReadThread *rt;         //读线程
    WriteThread *wt;        //写线程

    bool isLoading = false;
    QScrollBar *verticalScrollBar1;//视频列表滚轮
    QScrollBar *verticalScrollBar2;//视频列表滚轮

    MsgHead head;
    GetVideoListReq videoListSearch;
    int videoListPage;  //视频当前页
    int videoNum;       //上一次视频查询的数量

    MsgHead picHead;
    GetImageListReq picListSearch;
    int picListPage;//图片列表单前页
    int picNum;
    bool isPicLoading;

    // 视频列表本地版
    QStringList m_videoFiles;   // 保存所有视频路径
    int m_loadCount = 0;        // 每次加载数量
    const int ONCE_LOAD = 10;   // 每次加载条数
    // 提取视频首帧静态函数
    QImage getVideoFirstFrame(const QString &videoPath);

    int ListMode;//1-视频列表　2-图片列表
    // ================== 图片列表本地版 ==================
    QStringList m_imageFiles;    // 保存所有图片路径
    int m_imageLoadCount = 0;    // 图片每次加载计数
    const int IMAGE_ONCE_LOAD = 10; // 图片每次加载条数
    BigPicWidget *m_bigPicWidget; // 大图预览窗口
    // ====================================================

    Mat capframe;
    QImage capSaveImg;
    int capW,capH;

    BirdViewSideThread *bvsThread;
    Mat CarsideMat;

protected:
    void wheelEvent(QWheelEvent *event);
    /********************************************/
    /*利用鼠标事件实现无边框窗口的移动*/
    void mousePressEvent(QMouseEvent *event);
    void mouseMoveEvent(QMouseEvent *event);
    void mouseReleaseEvent(QMouseEvent *event);
    /*******************************************/
    bool m_Drag;
    QPoint m_DragPosition;

signals:
    void logoutSigal();
private slots:
    //行车模式
    void on_drivingModetoolButton_clicked();
    void DrivingVideo(Mat frame);
    void autoCapture();//自动截图

    void on_systemSettingtoolButton_clicked();
    void on_pushButton_2_clicked();
    void on_pushButton_3_clicked();
    void on_videoRecordtoolButton_clicked();
    void playVideo(QString path,int frameNum,QString videoName);//视频列表点播

    /*-----------------------------*/
    void on_video_listWidget_itemDoubleClicked(QListWidgetItem *item); // 新增双击事件
    void return2VideoList(); // 从播放页返回列表页（恢复按钮状态）

    void on_logoutBtn_clicked();

    //倒车模式
    void on_reverseModetoolButton_clicked();
    void ReverseVideoShow(Mat frame);

    //鸟瞰模式
    void BirdEyeVideoRT(Mat effec,Mat camera);
    void on_birdViewtoolButton_clicked();

    //特征图片列表
    void on_featureRecordtoolButton_clicked();
    void return2PicList();      //查看招牌后，退出回到照片列表
    void imageResearchSlot();
    void on_pic_listWidget_itemDoubleClicked(QListWidgetItem *item);
};

#endif // SYSTEMMAINWIN_H
