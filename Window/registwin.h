#ifndef REGISTWIN_H
#define REGISTWIN_H

#include <QWidget>
#include <QDebug>
#include <iostream>
#include <string>
#include <QMessageBox>
#include <QRegExpValidator>
#include "Thread/readthread.h"
#include "Thread/writethread.h"
#include "Connect/socketconnect.h"
#include <QCryptographicHash>
#include <QIcon>
#include "Tools/CRC.h"
#include <QDesktopWidget>
#include "Tools/md5tools.h"
#include <QMouseEvent>
using namespace std;

namespace Ui {
class RegistWin;
}

class RegistWin : public QWidget
{
    Q_OBJECT

public:
    explicit RegistWin(QWidget *parent = nullptr);
    ~RegistWin();

    //清空界面所有的输入框
    void Clear();
private:
    Ui::RegistWin *ui;
    bool isVisible1,isVisible2;
    SocketConnect* sc;
    ReadThread *rt;
    WriteThread *wt;
    MsgHead head;
    RegisterReq registInfo;
    VerifyCodeReq SMSInfo;
    //下一个窗口成员
    QString AccountBeReturned;
protected:
    /********************************************/
    /*利用鼠标事件实现无边框窗口的移动*/
    void mousePressEvent(QMouseEvent *event);
    void mouseMoveEvent(QMouseEvent *event);
    void mouseReleaseEvent(QMouseEvent *event);
    /*******************************************/
    bool m_Drag;
    QPoint m_DragPosition;
signals:
    //返回登录界面
    void back2Login(QString AccountBeReturned);
private slots:
    void on_cancel_pushButton_clicked();

    void isChecked(int flag);

    void on_ok_pushButton_clicked();
    void on_eyeBtn_clicked();
    void on_eyeBtn_2_clicked();
    void on_pushButton_clicked();
    void on_GetSMSCode_pushButton_clicked();
};

#endif // REGISTWIN_H
