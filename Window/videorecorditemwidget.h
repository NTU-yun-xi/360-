#ifndef VIDEORECORDITEMWIDGET_H
#define VIDEORECORDITEMWIDGET_H

#include <QWidget>
#include <QString>
#include <QFile>
#include <QPaintEvent>
#include <QDebug>
#include <QPushButton>

namespace Ui {
class VideoRecordItemWidget;
}

class VideoRecordItemWidget : public QWidget
{
    Q_OBJECT

public:
    explicit VideoRecordItemWidget(QString coverPath,QString videoPath,int currentFrame,int frameNum,QString videoName,QWidget *parent = nullptr);
    ~VideoRecordItemWidget();

    QString getVideoPath() const;
    void setVideoPath(const QString &value);

    void ChangeCover();

    QPushButton *getButton();

private:
    Ui::VideoRecordItemWidget *ui;
    QString videoPath;
    QString videoName;
    float frameNum;//视频总帧数
    float currentFrame;

signals:
    void sendVideo2Main(QString path,int currentFrame,QString videoName);
private slots:
    void on_pushButton_clicked();
};

#endif // VIDEORECORDITEMWIDGET_H
