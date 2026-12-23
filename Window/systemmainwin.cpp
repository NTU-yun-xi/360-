#include "systemmainwin.h"
#include "ui_systemmainwin.h"
#include <QDir>

SystemMainWin::SystemMainWin(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::SystemMainWin)
{
    qRegisterMetaType<Mat>("Mat");
    //获取屏幕的宽度和高度
    int screenWidth=QApplication::desktop()->width();
    int screenHeight=QApplication::desktop()->height();
    //计算坐标，移动到屏幕中间
    int x=(screenWidth-this->width())/2;
    int y=(screenHeight-this->height())/2;
    this->move(x,y);
    //窗口设置固定大小
    this->setFixedSize(1050,550);
    ui->setupUi(this);
    setWindowFlag(Qt::FramelessWindowHint);
    setAttribute(Qt::WA_TranslucentBackground);

    // 视频列表样式 改为网格4列排布
    ui->video_listWidget->setViewMode(QListView::IconMode);
    ui->video_listWidget->setFlow(QListView::LeftToRight);
    ui->video_listWidget->setIconSize(QSize(110, 70));   // 封面尺寸
    ui->video_listWidget->setGridSize(QSize(140, 110));  // 单元格大小，控制行列间距
    ui->video_listWidget->setResizeMode(QListWidget::Adjust);
    ui->video_listWidget->setUniformItemSizes(true);     // 统一条目尺寸
    ui->video_listWidget->setSpacing(8);                 // 条目间隙

    // ================== 初始化图片列表 ==================
    ui->pic_listWidget->setViewMode(QListView::IconMode);
    ui->pic_listWidget->setFlow(QListView::LeftToRight);
    ui->pic_listWidget->setIconSize(QSize(110, 70));
    ui->pic_listWidget->setGridSize(QSize(140, 110));
    ui->pic_listWidget->setResizeMode(QListWidget::Adjust);
    ui->pic_listWidget->setUniformItemSizes(true);
    ui->pic_listWidget->setSpacing(8);

    //视频播放界面
    this->player=new VideoPlayerWidget(this);
    ui->stackedWidget->addWidget(this->player);//索引为6
    connect(this->player,SIGNAL(toVideoList()),this,SLOT(return2VideoList()));

    // 初始化大图窗口
    m_bigPicWidget = new BigPicWidget(this);
    ui->stackedWidget->addWidget(m_bigPicWidget); // 索引 7
    connect(m_bigPicWidget, &BigPicWidget::back2PicList, this, &SystemMainWin::return2PicList);
    //摄像头线程
    this->cameThd=CameraThread::getInstance();
    connect(cameThd,SIGNAL(send2UI(Mat)),this,SLOT(DrivingVideo(Mat)));//行车模式，实时视频
    connect(cameThd,SIGNAL(send2ReverPage(Mat)),this,SLOT(ReverseVideoShow(Mat)));//倒车模式,实时视频
    connect(cameThd,SIGNAL(send2BirdEye(Mat,Mat)),this,SLOT(BirdEyeVideoRT(Mat,Mat)));//鸟瞰模式实时视频
    this->cameThd->start();
    this->cameThd->setIsRun(true);
    //开启定时器
    this->timer1=new QTimer();
    this->timer1->setInterval(15000);//设置计时间隔为15s
    this->timer1->start();
    connect(this->timer1,SIGNAL(timeout()),this,SLOT(autoCapture()));
    //第一次界面出来显示第一页
    this->cameThd->setModeType(1);//默认使用行车模式
    //默认进入行车模式
    this->ui->stackedWidget->setCurrentIndex(1);
    //创建读线程
    this->rt=ReadThread::getInstance();
    //创建写线程
    this->wt=WriteThread::getInstance();
    //视频列表
    this->isLoading=false;//滚轮不能继续出发查询
    this->verticalScrollBar1=ui->video_listWidget->verticalScrollBar();
    this->videoNum=0;
    this->ListMode = 1;
    this->m_loadCount = 0;

    this->verticalScrollBar2 = ui->pic_listWidget->verticalScrollBar();
    this->isPicLoading = false;

    this->capH = this->player->getVideoHeight();
    this->capW = this->player->getVideoWidth();

    this->bvsThread=BirdViewSideThread::getInstance();
    connect(this->bvsThread,SIGNAL(send2CarSide(Mat)),this->cameThd,SLOT(CarSideScene(Mat)));
    //connect(this->bvsThread,SIGNAL(restart()),this,SLOT(restartBirdT()));
    this->bvsThread->setVideoInit("./source/carMove.mp4");
    this->bvsThread->start();

    this->ipAddressInput=new IPAddress(ui->settingPage);
    this->ipAddressInput->move(340,110);

    // 绑定视频列表双击事件（核心：双击进入内嵌播放）
    connect(ui->video_listWidget, SIGNAL(itemDoubleClicked(QListWidgetItem*)),
            this, SLOT(on_video_listWidget_itemDoubleClicked(QListWidgetItem*)));
}

SystemMainWin::~SystemMainWin()
{
    delete ui;
    delete this->player;
}

QString SystemMainWin::getUserName() const
{
    return userName;
}

void SystemMainWin::setUserName(const QString &value)
{
    userName = value;
    this->ui->nameLabel->setText(userName);
}

QString SystemMainWin::getUserAccount() const
{
    return userAccount;
}

void SystemMainWin::setUserAccount(const QString &value)
{
    userAccount = value;
    qDebug()<<this->userAccount;
}

void SystemMainWin::VideoSearch()
{
    if(isLoading) return;
    isLoading = true;

    QString videoDirPath = QCoreApplication::applicationDirPath() + "/Driving_Video";
    QDir dir(videoDirPath);
    if (!dir.exists())
    {
        dir.mkpath(videoDirPath);
        isLoading = false;
        return;
    }

    // 只识别视频格式
    QStringList filters;
    filters << "*.mp4" << "*.avi" << "*.mov" << "*.mkv";
    dir.setNameFilters(filters);
    dir.setSorting(QDir::Time | QDir::Reversed); // 时间倒序：新的在上

    QFileInfoList fileList = dir.entryInfoList();
    if(fileList.isEmpty())
    {
        isLoading = false;
        return;
    }

    int total = fileList.size();
    int endIdx = qMin(m_loadCount + ONCE_LOAD, total);

    for (int i = m_loadCount; i < endIdx; ++i)
    {
        QFileInfo info = fileList[i];
        QString filePath = info.absoluteFilePath();
        QString fileName = info.fileName();
        QString timeStr = info.lastModified().toString("yyyy-MM-dd_HH:mm");

        // 提取首帧封面
        QImage coverImg = getVideoFirstFrame(filePath);
        QIcon icon;
        if(!coverImg.isNull())
        {
            icon = QIcon(QPixmap::fromImage(coverImg));
        }

        // 创建列表项 图文模式
        QListWidgetItem *item = new QListWidgetItem(ui->video_listWidget);
        item->setIcon(icon);
        // 显示：文件名 + 时间
        item->setText(QString("%1\n%2").arg(fileName).arg(timeStr));
        item->setSizeHint(QSize(180, 80)); // 条目高度适配封面
        item->setData(Qt::UserRole, filePath); // 保存完整路径
    }

    m_loadCount = endIdx;
    isLoading = false;

}

void SystemMainWin::searchPicture()
{
    if (isPicLoading) return;
    isPicLoading = true;

    // 图片保存路径（和你自动截图路径一致）
    QString imageDirPath = QCoreApplication::applicationDirPath() + "/screenshot_auto";
    QDir dir(imageDirPath);

    if (!dir.exists()) {
        dir.mkpath(imageDirPath);
        isPicLoading = false;
        return;
    }

    // 支持的图片格式
    QStringList filters;
    filters << "*.jpg" << "*.jpeg" << "*.png" << "*.bmp";
    dir.setNameFilters(filters);
    dir.setSorting(QDir::Time | QDir::Reversed); // 最新的在上

    QFileInfoList fileList = dir.entryInfoList();
    if (fileList.isEmpty()) {
        isPicLoading = false;
        return;
    }

    int total = fileList.size();
    int endIdx = qMin(m_imageLoadCount + IMAGE_ONCE_LOAD, total);

    for (int i = m_imageLoadCount; i < endIdx; ++i) {
        QFileInfo info = fileList[i];
        QString filePath = info.absoluteFilePath();
        QString fileName = info.fileName();
        QString timeStr = info.lastModified().toString("yyyy-MM-dd HH:mm:ss");

        // 加载图片缩略图
        QImage img(filePath);
        QIcon icon;
        if (!img.isNull()) {
            img = img.scaled(120, 68, Qt::KeepAspectRatio, Qt::SmoothTransformation);
            icon = QPixmap::fromImage(img);
        }

        QListWidgetItem *item = new QListWidgetItem(ui->pic_listWidget);
        item->setIcon(icon);
        item->setText(QString("%1\n%2").arg(fileName).arg(timeStr));
        item->setSizeHint(QSize(180, 80));
        item->setData(Qt::UserRole, filePath); // 存储完整路径
    }

    m_imageLoadCount = endIdx;
    isPicLoading = false;
}

QImage SystemMainWin::getVideoFirstFrame(const QString &videoPath)
{
    VideoCapture cap(videoPath.toStdString());
    if (!cap.isOpened())
    {
        qDebug() << "打开视频失败：" << videoPath;
        return QImage();
    }
    Mat frame;
    cap >> frame;
    cap.release();
    if (frame.empty()) return QImage();

    cvtColor(frame, frame, COLOR_BGR2RGB);
    QImage img(frame.data, frame.cols, frame.rows, QImage::Format_RGB888);
    // 缩放到封面尺寸 120*68 你可自己改
    return img.scaled(120, 68, Qt::KeepAspectRatio, Qt::SmoothTransformation);

}

void SystemMainWin::setListMode(int value)
{
    ListMode = value;
}

void SystemMainWin::wheelEvent(QWheelEvent *event)
{
    if (event->angleDelta().y() > 0) {
        // Scroll up
        QWidget::wheelEvent(event);
    } else {
        // Scroll down
        if(this->ListMode==1)
        {
            if (!isLoading &&  verticalScrollBar1->value()== verticalScrollBar1->maximum()) //滚动到最底部
            {
                isLoading = true;
                qDebug()<<"视频滚动条滚动到最底部";
                VideoSearch();
            }
        }
        else if (this->ListMode==2)
        {
            if (!isPicLoading &&  verticalScrollBar2->value()== verticalScrollBar2->maximum()) //滚动到最底部
            {
                isPicLoading = true;
                qDebug()<<"图片滚动条滚动到最底部";
                searchPicture();
            }
        }
        QWidget::wheelEvent(event);
    }
}

void SystemMainWin::mousePressEvent(QMouseEvent *event)
{
    if(event->button()==Qt::LeftButton)
    {
        m_Drag=true;
        m_DragPosition=event->globalPos()-this->pos();
        event->accept();
    }
}

void SystemMainWin::mouseMoveEvent(QMouseEvent *event)
{
    if(m_Drag && (event->buttons() && Qt::LeftButton ))
    {
        move(event->globalPos()-m_DragPosition);
        event->accept();
    }
}

void SystemMainWin::mouseReleaseEvent(QMouseEvent *event)
{
    m_Drag=false;
}

void SystemMainWin::on_drivingModetoolButton_clicked()
{
    this->bvsThread->setIsRun(false);
    this->ui->stackedWidget->setCurrentIndex(1);
    this->cameThd->setModeType(1);
}

void SystemMainWin::DrivingVideo(Mat frame)
{
    capframe=frame.clone();
    Mat frameT=frame.clone();
    //需要红蓝转换
    cvtColor(frameT,frameT,CV_BGR2RGB);
    this->drivingImg=QImage(frameT.data,frameT.cols,frameT.rows,QImage::Format_RGB888);
    this->capSaveImg=this->drivingImg.scaled(this->capW,this->capH);
    this->drivingImg=this->drivingImg.scaled(ui->drivingVideo->size());

    ui->drivingVideo->setPixmap(QPixmap::fromImage(drivingImg));
    update();
    this->capSaveImg = drivingImg;
}

void SystemMainWin::autoCapture()
{
    QDateTime current_date_time;
    QString timeStr=current_date_time.currentDateTime().toString("yyyy-MM-dd_HH:mm:ss");

    QString pSavePath = QCoreApplication::applicationDirPath()+ "/screenshot_auto/";
    QDir dir;
    if (!dir.exists(pSavePath)) {
        dir.mkpath(pSavePath);
        qDebug() << "创建截图文件夹成功：" << pSavePath;
    }
    pSavePath+=timeStr;
    pSavePath+=".jpg";
    qDebug()<<"自动截图的路径是:"<<pSavePath;

    QString upPath = "screenshot_auto";
    QString filename = timeStr + ".jpg";

    if(cameThd->getModeType()==1)//行车模式
    {
        qDebug()<<"行车模式自动截图";
        if (this->capSaveImg.isNull()) {
            qDebug() << "截图失败：capSaveImg 是空图片！";
            return;
        }

        // 7. 保存，并打印是否成功
        bool ok = this->capSaveImg.save(pSavePath);
        if (ok) {
            qDebug() << "截图保存成功！";
        } else {
            qDebug() << "截图保存失败！";
        }
        FileSplitThread *fileThread = new FileSplitThread();
        fileThread->setAccount(this->userAccount);
        fileThread->start();
        fileThread->enqueToQueue(upPath, filename, 0);
    }
}

void SystemMainWin::on_systemSettingtoolButton_clicked()
{
    this->bvsThread->setIsRun(false);
    this->ui->stackedWidget->setCurrentIndex(5);
    QSettings *settingConfig=new QSettings("./systemInit.ini",QSettings::IniFormat);
    this->ipAddressInput->setIp(settingConfig->value("/set/ip").toString());
    ui->port_lineEdit->setText(settingConfig->value("/set/port").toString());
    ui->memoryEdt->setText(settingConfig->value("/set/storage").toString());
    ui->radioButton->setChecked(settingConfig->value("/set/autoDeletion").toBool());
}

void SystemMainWin::on_pushButton_2_clicked()
{
    // 设置检测模式为1（车辆检测）
    this->cameThd->setDetectMode(1);
    qDebug() << "切换到车辆检测模式";
}

void SystemMainWin::on_pushButton_3_clicked()
{
    // 设置检测模式为2（红绿灯检测）
    this->cameThd->setDetectMode(2);
    qDebug() << "切换到红绿灯检测模式";
}

//视频列表界面
void SystemMainWin::on_videoRecordtoolButton_clicked()
{
    this->bvsThread->setIsRun(false);
    //进入视频列表
    this->ui->stackedWidget->setCurrentIndex(0);
    this->videoNum=0;
    this->videoListPage=1;
    this->ui->video_listWidget->clear();
    m_loadCount = 0;
    this->VideoSearch();
}

void SystemMainWin::playVideo(QString path, int frameNum, QString videoName)
{
    ui->birdViewtoolButton->setEnabled(false);
    ui->drivingModetoolButton->setEnabled(false);
    ui->featureRecordtoolButton->setEnabled(false);
    ui->reverseModetoolButton->setEnabled(false);
    ui->systemSettingtoolButton->setEnabled(false);
    ui->videoRecordtoolButton->setEnabled(false);
    ui->logoutBtn->setEnabled(false);

    this->player->stopVideoThread();
    this->player->account=this->userAccount;
    this->player->setVideoPath(path);
    this->player->setVideoName(videoName);
    qDebug()<<"play videoPath:"<<this->player->getVideoPath();
    player->videoInitial(path);
    this->player->openVideo(frameNum);

    ui->stackedWidget->setCurrentIndex(6);
}

void SystemMainWin::on_video_listWidget_itemDoubleClicked(QListWidgetItem *item)
{
    // 1. 获取视频路径和名称
    QString videoPath = item->data(Qt::UserRole).toString();
    if (videoPath.isEmpty() || !QFile::exists(videoPath)) {
        QMessageBox::warning(this, "错误", "视频文件不存在！");
        return;
    }
    QFileInfo fileInfo(videoPath);
    QString videoName = fileInfo.fileName();

    // 3. 初始化播放（不自动播放）
    playVideo(videoPath, 0, videoName);
}


void SystemMainWin::return2VideoList()
{
    // 恢复所有按钮的可用状态
    ui->birdViewtoolButton->setEnabled(true);
    ui->drivingModetoolButton->setEnabled(true);
    ui->featureRecordtoolButton->setEnabled(true);
    ui->reverseModetoolButton->setEnabled(true);
    ui->systemSettingtoolButton->setEnabled(true);
    ui->videoRecordtoolButton->setEnabled(true);
    ui->logoutBtn->setEnabled(true);

    // 切回视频列表页（原有逻辑保留）
    ui->stackedWidget->setCurrentIndex(0);
}

void SystemMainWin::on_logoutBtn_clicked()
{
    // 1. 检查是否有上传任务
    if(!this->player->isEmpty())
    {
        QMessageBox::warning(this,"登出提醒","还有图片正在上传，请稍后再试！");
        return;
    }

    // 2. 弹出确认退出对话框
    QMessageBox::StandardButton reply = QMessageBox::question(
        this, "确认退出", "你确定要退出登录吗？",
        QMessageBox::Yes | QMessageBox::No
    );

    if (reply != QMessageBox::Yes) {
        return; // 取消退出
    }
    // 3. 禁用按钮，防止重复点击
    ui->logoutBtn->setEnabled(false);
    qDebug() << "用户确认退出，开始发送登出请求...";


    // 4. 连接信号（执行一次自动断开）
    connect(rt, &ReadThread::exit_Request_Result, this, [=](int errCode) {
        // 【自动断开】执行一次就断开
        disconnect(rt, &ReadThread::exit_Request_Result, this, nullptr);

        // ================== 服务器退出失败 → 不退出、恢复按钮 ==================
        if (errCode != SUCCESS)
        {
            QMessageBox::warning(this, "退出失败", "服务器拒绝退出，请稍后再试！");
            ui->logoutBtn->setEnabled(true);  // 恢复按钮
            return;                           // 不退出程序
        }

        // ================== 服务器退出成功 → 安全释放资源并关闭 ==================
        qDebug() << "服务器允许退出，开始释放资源";

        // 停止心跳线程
        HeartBeatThread* hbThread = HeartBeatThread::getInstance();
        if (hbThread) {
            hbThread->stopThread();
            hbThread->wait();
        }

        // 停止摄像头
        if (cameThd) {
            cameThd->setIsOver(true);
            cameThd->quit();
            cameThd->wait(1000);
        }

        // 停止播放器
        if (player) {
            player->endAllThread();
        }

        // 停止读写线程
        if (rt) {
            rt->stopThread();
            rt->quit();
            rt->wait(500);
        }
        if (wt) {
            wt->stopThread();
            wt->quit();
            wt->wait(500);
        }

        QMessageBox::information(this, "登出成功", "已安全退出");
        exit(0);

    });

    // 2. 组登出包
    ExitReq Exit;
    memset(&Exit, 0, sizeof(ExitReq));

    string userAccount1=userAccount.toStdString();
    const char* Account = userAccount1.c_str();
    memcpy(Exit.account, Account, sizeof (Exit.account));

    memset(&head, 0, sizeof(MsgHead));

    head.cmd = REQ_EXIT;
    head.body_len = sizeof (ExitReq);

    unsigned int crc = CRC32::crc32(
                (const unsigned char*)&Exit,
                sizeof (ExitReq)
    );

    head.crc32 = crc;

    if(wt != nullptr)
    {
        this->wt->setData(head, &Exit);
    }
}

void SystemMainWin::on_reverseModetoolButton_clicked()
{
    this->bvsThread->setIsRun(false);
    this->ui->stackedWidget->setCurrentIndex(2);
    this->cameThd->setModeType(2);
}

void SystemMainWin::ReverseVideoShow(Mat frame)
{
    Mat frameR=frame.clone();
    //需要红蓝转换
    cvtColor(frameR,frameR,CV_BGR2RGB);
    this->reverserImg=QImage(frameR.data,frameR.cols,frameR.rows,QImage::Format_RGB888);
    this->reverserImg=this->reverserImg.scaled(ui->reverseVideo->size());
    ui->reverseVideo->setPixmap(QPixmap::fromImage(reverserImg));
    update();
    this->capSaveImg = this->reverserImg;
}

void SystemMainWin::BirdEyeVideoRT(Mat effec, Mat camera)
{
    Mat frameC=camera.clone();
    Size size(300,475);//UI
    Mat frameB1=effec.clone();//已经拼接上车前的画面
//    imshow("frameB1",frameB1);
    Mat resizeB1;
    cv::resize(frameB1,resizeB1,size);//


//    imshow("resizeB1",resizeB1);
//    Mat resizeB2;
//    cv::resize(this->CarsideMat,resizeB2,size);


//    Mat resizeB=resizeB1+resizeB2;

//    imshow("resizeB",resizeB1);
    waitKey(10);
    //需要红蓝转换
    cvtColor(resizeB1,resizeB1,CV_BGR2RGB);
    cvtColor(frameC,frameC,CV_BGR2RGB);
    this->birdImgLeft=QImage(resizeB1.data,resizeB1.cols,resizeB1.rows,QImage::Format_RGB888);
    this->birdImgLeft=this->birdImgLeft.scaled(ui->birdEyeLabel->width(),ui->birdEyeLabel->height());
    ui->birdEyeLabel->setPixmap(QPixmap::fromImage(birdImgLeft));

    this->birdImgRight=QImage(frameC.data,frameC.cols,frameC.rows,QImage::Format_RGB888);
    this->birdImgRight=this->birdImgRight.scaled(ui->realTimeLabel->size());
    ui->realTimeLabel->setPixmap(QPixmap::fromImage(birdImgRight));

    update();
}

void SystemMainWin::on_birdViewtoolButton_clicked()
{
    this->bvsThread->setIsRun(true);
    this->ui->stackedWidget->setCurrentIndex(3);
    this->cameThd->setModeType(3);
}

void SystemMainWin::on_featureRecordtoolButton_clicked()
{
    this->bvsThread->setIsRun(false);

    this->setListMode(2);
    this->ui->stackedWidget->setCurrentIndex(4);
    this->picNum=0;
    this->picListPage=1;
    this->ui->pic_listWidget->clear();
    this->m_imageLoadCount = 0;
    this->isPicLoading = false;
    this->searchPicture();
}

void SystemMainWin::return2PicList()
{
    ui->stackedWidget->setCurrentIndex(4);
}

void SystemMainWin::imageResearchSlot()
{
    ui->stackedWidget->setCurrentIndex(4);
}

void SystemMainWin::on_pic_listWidget_itemDoubleClicked(QListWidgetItem *item)
{
    QString imagePath = item->data(Qt::UserRole).toString();
    if (imagePath.isEmpty() || !QFile::exists(imagePath)) {
        QMessageBox::warning(this, "提示", "图片不存在！");
        return;
    }

    // 使用 BigPicWidget 显示大图
    m_bigPicWidget->ShowPicture(imagePath);
    int pageIndex = ui->stackedWidget->indexOf(m_bigPicWidget);
    qDebug() << "大图页面索引：" << pageIndex; // 看输出是否正确

    // 5. 切换页面
    ui->stackedWidget->setCurrentIndex(pageIndex);
}

void SystemMainWin::on_last_page_clicked()
{

}

void SystemMainWin::on_next_page_clicked()
{

}
