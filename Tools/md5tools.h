#ifndef MD5TOOLS_H
#define MD5TOOLS_H

#include <QString>
#include <QCryptographicHash>

class MD5Tools
{
public:
    MD5Tools();
    static QString generateMD5(const QString &value);
};

#endif // MD5TOOLS_H
