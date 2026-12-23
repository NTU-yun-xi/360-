#include "videoplayerwidget.h"
#include "ui_videoplayerwidget.h"
#include <QDir>
#include <QDateTime>

VideoPlayerWidget::VideoPlayerWidget(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::VideoPlayerWidget)
{
    ui->setupUi(this);
    ui->showVideo->setPixmap(QPixmap(QString::fromUtf8("VideoCover/cover1.png")));
    ui->showVideo->setScaledContents(true);

    this->videoPlayThread = VideoPlayThread::getInstance();
    this->spt = new FileSplitThread();

    if (!videoPlayThread->isRunning())
        videoPlayThread->start();

    videoEnd = false;
    playSpeed = 1.0;       // 初始化倍速为1.0
    totalSeconds = 10;     // 初始化总时长10秒
    m_isFirstPause = true; // 首次打开暂停
    m_isPlaying = false;
}

VideoPlayerWidget::~VideoPlayerWidget()
{
    delete ui;
}

void VideoPlayerWidget::stopVideoThread()
{
    videoPlayThread->pauseThread();
    videoPlayThread->setCurrentPage(0);
    videoEnd = true;
    Img = QImage();
    ui->showVideo->clear();
    ui->label_2->setText("0");
    update();
}

// ====================== 播放/暂停 100% 生效 ======================
void VideoPlayerWidget::on_playBtn_clicked()
{
    if (videoEnd)
    {
        videoPlayThread->setCurrentPage(0);
        videoPlayThread->resumeThread();
        ui->playBtn->setText("暂停");
        videoEnd = false;
        m_isPlaying = true;
        return;
    }

    if (videoPlayThread->getIsRun())
    {
        videoPlayThread->pauseThread();
        ui->playBtn->setText("播放");
        m_isPlaying = false;
    }
    else
    {
        videoPlayThread->resumeThread();
        ui->playBtn->setText("暂停");
        m_isPlaying = true;
    }
}

int VideoPlayerWidget::getCurrentSeconds()
{
    // 总帧数300 = 10秒 → 30帧/秒，当前秒数 = 当前帧 / 30
    return qRound(videoPlayThread->getCurrentPage() / 30.0);
}


// ====================== 修复绿屏 + 画面显示 ======================
void VideoPlayerWidget::ChangeData(int current, Mat frame)
{
    if (frame.empty()) return;

    // 直接使用线程传递的RGB帧，无需再转换
    this->Img = QImage(frame.data, frame.cols, frame.rows,
                       frame.step, QImage::Format_RGB888); // 补充step参数（关键！）
    this->Img = Img.scaled(ui->showVideo->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation);

    ui->label_2->setText(QString::number(current));
    ui->label_5->setText(QString::number(getCurrentSeconds()));
    ui->horizontalSlider->setValue(current);
    update();
}

void VideoPlayerWidget::on_horizontalSlider_sliderPressed()
{
    videoPlayThread->pauseThread();
}

void VideoPlayerWidget::on_horizontalSlider_sliderReleased()
{
    videoPlayThread->setCurrentPage(ui->horizontalSlider->value());
    videoPlayThread->resumeThread();
}

void VideoPlayerWidget::on_exitBtn_clicked()
{
    stopVideoThread();
    emit toVideoList();
}

void VideoPlayerWidget::playEndSlot()
{
    ui->playBtn->setText("播放");
    videoEnd = true;
}

// ====================== 修复帧数获取 ======================
void VideoPlayerWidget::videoInitial(QString path)
{
    videoPlayThread->setVideoPath(path.toStdString());
    videoPlayThread->initVideo();

    videoPlayThread->setSleepMs(qRound(40 / playSpeed));

    int totalFrames = videoPlayThread->getTotalPages();
    if (totalFrames <= 0) totalFrames = 300;

    ui->horizontalSlider->setRange(0, totalFrames);
    ui->label_4->setText(QString::number(totalFrames));
    ui->label_6->setText(QString::number(totalSeconds));

    // 绑定信号（确保只绑定一次）
    static bool isConnected = false;
    if (!isConnected) {
        connect(videoPlayThread, SIGNAL(send2UI(int,Mat)), this, SLOT(ChangeData(int,Mat)), Qt::BlockingQueuedConnection);
        connect(videoPlayThread, SIGNAL(videoOver()), this, SLOT(playEndSlot()), Qt::BlockingQueuedConnection);
        isConnected = true;
    }
//    connect(videoPlayThread, SIGNAL(send2UI(int,Mat)), this, SLOT(ChangeData(int,Mat)), Qt::BlockingQueuedConnection);
//    connect(videoPlayThread, SIGNAL(videoOver()), this, SLOT(playEndSlot()), Qt::BlockingQueuedConnection);
}

void VideoPlayerWidget::openVideo(int frame)
{
    stopVideoThread();
    videoInitial(videoPath);
    videoPlayThread->setCurrentPage(frame);
    videoPlayThread->pauseThread();
    ui->playBtn->setText("播放");
    videoEnd = false;
    m_isFirstPause = true;
    m_isPlaying = false;

    // 初始化显示：当前帧0，当前秒数0
    ui->label_2->setText("0");
    ui->label_5->setText("0");
    ui->horizontalSlider->setValue(0);
}

void VideoPlayerWidget::paintEvent(QPaintEvent *e)
{
    if (!Img.isNull())
        ui->showVideo->setPixmap(QPixmap::fromImage(Img));
}

void VideoPlayerWidget::on_captureBtn_clicked()
{

    //拍照的存储路径
    QDateTime datetime;
    QString timestr=datetime.currentDateTime().toString("yyyy-MM-dd_HH:mm:ss");
    qDebug()<<timestr;
    QString pSavePath = QCoreApplication::applicationDirPath()+ "/screenshot_manual/";
    QDir dir;
    if (!dir.exists(pSavePath)) {
        dir.mkpath(pSavePath);
        qDebug() << "创建截图文件夹成功：" << pSavePath;
    }
    pSavePath+=timestr;
    pSavePath+=".jpg";
    qDebug()<<"手动截图的图片路径是:"<<pSavePath;
    QString uppath = "screenshot_manual";
    QString filename = timestr + ".jpg";
    this->Img.save(pSavePath);
    this->spt->setAccount(account);
    this->spt->start();
    this->spt->enqueToQueue(uppath, filename, 0);
}

void VideoPlayerWidget::on_rationcomboBox_currentIndexChanged(int index)
{
    // 假设下拉框选项：0=1x,1=1.5x,2=2x,3=0.5x
    switch(index) {
        case 0: playSpeed = 0.5; break;
        case 1: playSpeed = 1.0; break;
        case 2: playSpeed = 2.0; break;
        default: playSpeed = 1.0;
    }
    // 更新线程休眠时间（控制倍速）
    videoPlayThread->setSleepMs(qRound(40 / playSpeed));
}

void VideoPlayerWidget::setVideoName(const QString &value)
{
    videoName = value;
}

void VideoPlayerWidget::addPath(QString path, int type)
{

}

int VideoPlayerWidget::getVideoWidth()
{
    return 0;
}

int VideoPlayerWidget::getVideoHeight()
{
    return 0;
}

bool VideoPlayerWidget::isEmpty()
{
    return true;
}

void VideoPlayerWidget::endAllThread()
{

}

QString VideoPlayerWidget::getVideoPath() const
{
    return videoPath;
}

void VideoPlayerWidget::setVideoPath(const QString &value)
{
    videoPath = value;
}
