/********************************************************************************
** Form generated from reading UI file 'csettinginit.ui'
**
** Created by: Qt User Interface Compiler version 5.9.8
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_CSETTINGINIT_H
#define UI_CSETTINGINIT_H

#include <QtCore/QVariant>
#include <QtWidgets/QAction>
#include <QtWidgets/QApplication>
#include <QtWidgets/QButtonGroup>
#include <QtWidgets/QFrame>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QRadioButton>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_CSettingInit
{
public:
    QFrame *frame1;
    QLabel *title_label;
    QLabel *iplabel;
    QLabel *label;
    QLabel *portlabel;
    QLabel *portlabel_3;
    QLabel *portlabel_4;
    QPushButton *pushButton;
    QPushButton *pushButton_3;
    QRadioButton *radioButton;
    QLineEdit *memoryEdt;
    QLineEdit *port_lineEdit;

    void setupUi(QWidget *CSettingInit)
    {
        if (CSettingInit->objectName().isEmpty())
            CSettingInit->setObjectName(QStringLiteral("CSettingInit"));
        CSettingInit->resize(998, 530);
        frame1 = new QFrame(CSettingInit);
        frame1->setObjectName(QStringLiteral("frame1"));
        frame1->setGeometry(QRect(10, 10, 950, 531));
        QFont font;
        font.setPointSize(11);
        frame1->setFont(font);
        frame1->setStyleSheet(QLatin1String("#frame1{\n"
"	font: 11pt \"Ubuntu\";\n"
"border-image: url(:/images/background.png);\n"
"}"));
        frame1->setFrameShape(QFrame::StyledPanel);
        frame1->setFrameShadow(QFrame::Raised);
        title_label = new QLabel(frame1);
        title_label->setObjectName(QStringLiteral("title_label"));
        title_label->setGeometry(QRect(250, 40, 501, 41));
        QPalette palette;
        QBrush brush(QColor(238, 238, 236, 255));
        brush.setStyle(Qt::SolidPattern);
        palette.setBrush(QPalette::Active, QPalette::WindowText, brush);
        palette.setBrush(QPalette::Active, QPalette::Text, brush);
        palette.setBrush(QPalette::Active, QPalette::ButtonText, brush);
        palette.setBrush(QPalette::Inactive, QPalette::WindowText, brush);
        palette.setBrush(QPalette::Inactive, QPalette::Text, brush);
        palette.setBrush(QPalette::Inactive, QPalette::ButtonText, brush);
        palette.setBrush(QPalette::Disabled, QPalette::WindowText, brush);
        palette.setBrush(QPalette::Disabled, QPalette::Text, brush);
        palette.setBrush(QPalette::Disabled, QPalette::ButtonText, brush);
        title_label->setPalette(palette);
        title_label->setStyleSheet(QLatin1String("font: 11pt \"Ubuntu\";\n"
"color: rgb(238, 238, 236);"));
        iplabel = new QLabel(frame1);
        iplabel->setObjectName(QStringLiteral("iplabel"));
        iplabel->setGeometry(QRect(220, 110, 201, 50));
        iplabel->setStyleSheet(QLatin1String("font: 11pt \"Ubuntu\";\n"
"color: rgb(238, 238, 236);"));
        label = new QLabel(frame1);
        label->setObjectName(QStringLiteral("label"));
        label->setGeometry(QRect(400, 230, 51, 51));
        label->setStyleSheet(QLatin1String("color: rgb(238, 238, 236);\n"
"font: 11pt \"Ubuntu\";"));
        portlabel = new QLabel(frame1);
        portlabel->setObjectName(QStringLiteral("portlabel"));
        portlabel->setGeometry(QRect(220, 170, 191, 50));
        portlabel->setStyleSheet(QLatin1String("font: 11pt \"Ubuntu\";\n"
"color: rgb(238, 238, 236);"));
        portlabel_3 = new QLabel(frame1);
        portlabel_3->setObjectName(QStringLiteral("portlabel_3"));
        portlabel_3->setGeometry(QRect(220, 230, 191, 50));
        portlabel_3->setStyleSheet(QLatin1String("font: 11pt \"Ubuntu\";\n"
"color: rgb(238, 238, 236);"));
        portlabel_4 = new QLabel(frame1);
        portlabel_4->setObjectName(QStringLiteral("portlabel_4"));
        portlabel_4->setGeometry(QRect(220, 290, 120, 50));
        QSizePolicy sizePolicy(QSizePolicy::Preferred, QSizePolicy::Preferred);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(portlabel_4->sizePolicy().hasHeightForWidth());
        portlabel_4->setSizePolicy(sizePolicy);
        portlabel_4->setStyleSheet(QLatin1String("font: 11pt \"Ubuntu\";\n"
"color: rgb(238, 238, 236);"));
        portlabel_4->setAlignment(Qt::AlignCenter);
        pushButton = new QPushButton(frame1);
        pushButton->setObjectName(QStringLiteral("pushButton"));
        pushButton->setGeometry(QRect(250, 400, 90, 50));
        pushButton->setStyleSheet(QStringLiteral("font: 24pt \"Ubuntu\";"));
        pushButton_3 = new QPushButton(frame1);
        pushButton_3->setObjectName(QStringLiteral("pushButton_3"));
        pushButton_3->setGeometry(QRect(660, 400, 90, 50));
        pushButton_3->setStyleSheet(QLatin1String("font: 24pt \"Ubuntu\";\n"
"color: rgb(238, 238, 236);\n"
"background-color: rgb(239, 41, 41);"));
        radioButton = new QRadioButton(frame1);
        radioButton->setObjectName(QStringLiteral("radioButton"));
        radioButton->setGeometry(QRect(350, 310, 16, 20));
        memoryEdt = new QLineEdit(frame1);
        memoryEdt->setObjectName(QStringLiteral("memoryEdt"));
        memoryEdt->setGeometry(QRect(350, 240, 50, 31));
        QSizePolicy sizePolicy1(QSizePolicy::Minimum, QSizePolicy::Fixed);
        sizePolicy1.setHorizontalStretch(0);
        sizePolicy1.setVerticalStretch(0);
        sizePolicy1.setHeightForWidth(memoryEdt->sizePolicy().hasHeightForWidth());
        memoryEdt->setSizePolicy(sizePolicy1);
        memoryEdt->setMinimumSize(QSize(50, 30));
        memoryEdt->setStyleSheet(QLatin1String("#port_lineEdit{\n"
"	border-radius:3px;\n"
"}"));
        port_lineEdit = new QLineEdit(frame1);
        port_lineEdit->setObjectName(QStringLiteral("port_lineEdit"));
        port_lineEdit->setGeometry(QRect(350, 180, 250, 30));
        sizePolicy1.setHeightForWidth(port_lineEdit->sizePolicy().hasHeightForWidth());
        port_lineEdit->setSizePolicy(sizePolicy1);
        port_lineEdit->setMinimumSize(QSize(250, 30));
        port_lineEdit->setStyleSheet(QLatin1String("#port_lineEdit{\n"
"	border-radius:3px;\n"
"}"));

        retranslateUi(CSettingInit);

        QMetaObject::connectSlotsByName(CSettingInit);
    } // setupUi

    void retranslateUi(QWidget *CSettingInit)
    {
        CSettingInit->setWindowTitle(QApplication::translate("CSettingInit", "Form", Q_NULLPTR));
        title_label->setText(QApplication::translate("CSettingInit", "360\302\260\346\231\272\350\203\275\350\241\214\350\275\246\350\276\205\345\212\251\347\263\273\347\273\237 v1.0", Q_NULLPTR));
        iplabel->setText(QApplication::translate("CSettingInit", "\346\234\215\345\212\241\345\231\250\347\263\273\347\273\237IP\357\274\232", Q_NULLPTR));
        label->setText(QApplication::translate("CSettingInit", "GB", Q_NULLPTR));
        portlabel->setText(QApplication::translate("CSettingInit", "\346\234\215\345\212\241\345\231\250\347\253\257\345\217\243\345\217\267\357\274\232", Q_NULLPTR));
        portlabel_3->setText(QApplication::translate("CSettingInit", "\346\234\254\345\234\260\345\255\230\345\202\250\345\244\247\345\260\217\357\274\232", Q_NULLPTR));
        portlabel_4->setText(QApplication::translate("CSettingInit", "\345\255\230\346\273\241\350\207\252\345\212\250\345\210\240\351\231\244", Q_NULLPTR));
        pushButton->setText(QApplication::translate("CSettingInit", "\347\241\256\345\256\232", Q_NULLPTR));
        pushButton_3->setText(QApplication::translate("CSettingInit", "\351\200\200\345\207\272", Q_NULLPTR));
        radioButton->setText(QString());
        memoryEdt->setText(QString());
    } // retranslateUi

};

namespace Ui {
    class CSettingInit: public Ui_CSettingInit {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_CSETTINGINIT_H
