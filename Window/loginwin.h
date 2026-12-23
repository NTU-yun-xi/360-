#ifndef LOGINWIN_H
#define LOGINWIN_H

#include <QWidget>
#include "Connect/protocol.h"
#include <QDebug>
#include <QIcon>
#include <QMessageBox>
#include <QRegExpValidator>
#include "Connect/socketconnect.h"
#include "Thread/readthread.h"
#include "Thread/writethread.h"
#include <iostream>
#include <QString>
#include "Tools/CRC.h"
#include <QMouseEvent>
#include <QCryptographicHash>
#include "Control/verificationcode.h"
#include "Window/systemmainwin.h"
#include "Window/registwin.h"
#include "Thread/heartbeatthread.h"

namespace Ui {
class LoginWin;
}

class LoginWin : public QWidget
{
    Q_OBJECT

public:
    explicit LoginWin(QWidget *parent = nullptr);
    ~LoginWin();

    //设置密码可见性标志
    bool getPwdVisFlag() const;
    void setPwdVisFlag(bool value);

    //对密码进行MD5加密
    QString generateMD5(const QString &value);

    //清空界面所有的编辑框
    void Clear();

private:
    Ui::LoginWin *ui;
    bool pwdVisFlag;//密码可见与否的标志
    SocketConnect *sc;
    ReadThread *rt;
    WriteThread *wt;
    MsgHead head;
    LoginReq loginInfo;
    VerificationCode *VerifyCode;
    //系统主界面
    SystemMainWin *sysMainWin;
    //注册界面
    RegistWin *regWin;
protected:
    /********************************************/
    /*利用鼠标事件实现无边框窗口的移动*/
    void mousePressEvent(QMouseEvent *event);
    void mouseMoveEvent(QMouseEvent *event);
    void mouseReleaseEvent(QMouseEvent *event);
    /*******************************************/
    bool m_Drag;
    QPoint m_DragPosition;
private slots:
    void on_cancel_pushButton_clicked();
    void on_login_pushButton_clicked();

    void on_eyeBtn_clicked();
    //返回包读取检测
    void isChecked(int flag,QString UserName,QString uid);
    void on_regist_pushButton_clicked();

    void on_pushButton_clicked();

    void on_pushButton_2_clicked();

    void logoutSlot();
    //注册界面返回，让登录界面重现
    void regWinBackThisReShow(QString);
signals:
    void cancel_pushButton_clicked();

};

#endif // LOGINWIN_H
