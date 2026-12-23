#include "verificationcode.h"

VerificationCode::VerificationCode(QWidget *parent)
    : QFrame(parent)
{
    this->setStyleSheet("background-color:white");
    this->setFixedSize(120, 45);
    this->width = 120;
    this->height = 45;
    this->setLineWidth(1);
    this->setMidLineWidth(2);
    this->setFrameShape(QFrame::Box);
    this->setFrameShadow(QFrame::Raised);

    // 初始化随机种子（Qt 5.10+ 推荐用法）
    qsrand(QTime::currentTime().msec() + QTime::currentTime().second() * 1000);
    this->generateRandomCode();
}

// 生成验证码（剔除易混淆字符：0/O、1/l/I）
void VerificationCode::generateRandomCode()
{
    this->code.clear();

    // 安全字符池
    const QString nums = "23456789";
    const QString upper = "ABCDEFGHJKLMNPQRSTUVWXYZ";
    const QString lower = "abcdefghjkmnpqrstuvwxyz";

    for (int i = 0; i < 4; i++) {
        int kind = qrand() % 3;
        if (kind == 0) {
            int idx = qrand() % nums.size();
            code += nums[idx];
        } else if (kind == 1) {
            int idx = qrand() % upper.size();
            code += upper[idx];
        } else {
            int idx = qrand() % lower.size();
            code += lower[idx];
        }
    }
}

// 绘制验证码（Ubuntu 友好版）
void VerificationCode::paintEvent(QPaintEvent *e)
{
    Q_UNUSED(e);
    QPainter painter(this);
    painter.setRenderHint(QPainter::TextAntialiasing);

    // ====================== 关键修改：跨平台通用字体 ======================
    // 不使用微软雅黑，Ubuntu 自带字体完美显示
    QFont font;
    font.setFamily("Monospace");        // 等宽字体，所有系统都自带
    font.setBold(true);                 // 加粗
    font.setPixelSize(25);              // 用像素大小，不使用点号，跨平台一致
    font.setStyleStrategy(QFont::NoAntialias); // 验证码更清晰
    painter.setFont(font);

    // 噪点
    for (int i = 0; i < 150; i++) {
        painter.setPen(QColor(qrand()%256, qrand()%256, qrand()%256));
        painter.drawPoint(qrand() % width, qrand() % height);
    }

    // 干扰线
    for (int i = 0; i < 5; i++) {
        painter.setPen(QColor(qrand()%256, qrand()%256, qrand()%256));
        painter.drawLine(
            qrand() % width, qrand() % height,
            qrand() % width, qrand() % height
        );
    }

    // 固定位置绘制，绝不越界
    int charWidth = width / 4;
    int charHeight = 30;
    int yOffset = (height - charHeight) / 2;

    for (int i = 0; i < 4; i++) {
        painter.setPen(QColor(qrand()%256, qrand()%256, qrand()%256));
        painter.drawText(
            i * charWidth, yOffset,
            charWidth, charHeight,
            Qt::AlignCenter,
            QString(code[i])
        );
    }
}

void VerificationCode::mousePressEvent(QMouseEvent *e)
{
    Q_UNUSED(e);
    generateRandomCode();
    update();
}

QString VerificationCode::getCode() const
{
    return code;
}
