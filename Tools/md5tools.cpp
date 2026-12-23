#include "md5tools.h"

MD5Tools::MD5Tools()
{

}

QString MD5Tools::generateMD5(const QString &value)
{
    QString md5;
    QByteArray bb;
    bb=QCryptographicHash::hash(value.toUtf8(),QCryptographicHash::Md5);
    md5.append(bb.toHex());
    return md5;
}
