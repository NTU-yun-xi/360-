#include "socketconnect.h"
#include <QMessageBox>

SocketConnect* SocketConnect::sc=nullptr;

//构造函数
SocketConnect::SocketConnect()
{
    this->socketfd = socket(AF_INET,SOCK_STREAM,0); //创建套接字描述符
    this->len=sizeof (struct sockaddr_in);  //地址的长度
}

string SocketConnect::getIPAddr() const
{
    return IPAddr;
}

void SocketConnect::setIPAddr(const string &value)
{
    IPAddr = value;
}

int SocketConnect::getPortNum() const
{
    return portNum;
}

void SocketConnect::setPortNum(int value)
{
    portNum = value;
}

//获取单例
SocketConnect *SocketConnect::getInstance()
{
    if(SocketConnect::sc == nullptr)
    {
        SocketConnect::sc = new SocketConnect();
    }
    return SocketConnect::sc;
}

void SocketConnect::createConnect()
{
    if(socketfd == -1)
    {
        perror("socket error1");
    }
    else
    {
        this->sockAddrIn.sin_family= AF_INET;
        this->sockAddrIn.sin_port=htons(this->portNum);
        this->sockAddrIn.sin_addr.s_addr=inet_addr(this->IPAddr.c_str());

        if(::connect(socketfd,(const sockaddr*)&sockAddrIn,len) == -1 )
        {
            perror("connect error2");
            QMessageBox::warning(nullptr,"连接提示","连接失败！");
            exit(1);
        }
    }
}

void SocketConnect::CloseConnect()
{
    if(socketfd==-1)
    {
        perror("socket error..");
    }
    else
    {
        close(socketfd);
    }
}

int SocketConnect::getSocketfd() const
{
    return socketfd;
}
