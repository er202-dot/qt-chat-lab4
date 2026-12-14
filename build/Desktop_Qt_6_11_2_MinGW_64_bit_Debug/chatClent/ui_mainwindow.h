/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.11.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QFormLayout>
#include <QtWidgets/QFrame>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStackedWidget>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QVBoxLayout *verticalLayout;
    QLabel *titlelabel;
    QStackedWidget *stackedWidget;
    QWidget *chatPage;
    QVBoxLayout *verticalLayout_2;
    QHBoxLayout *horizontalLayout;
    QTextEdit *roomtextEdit;
    QListWidget *userlistWidget;
    QHBoxLayout *horizontalLayout_2;
    QLineEdit *saylineEdit;
    QPushButton *sendButton;
    QPushButton *loginoutButton;
    QWidget *loginPage;
    QFrame *loginframe;
    QWidget *formLayoutWidget;
    QFormLayout *formLayout;
    QLineEdit *serverAddressEdit;
    QLabel *label_3;
    QLineEdit *usernameEdit;
    QLabel *label_2;
    QPushButton *loginButton;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(527, 403);
        MainWindow->setStyleSheet(QString::fromUtf8("#titlelabel{\n"
"    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #b8c8ff, stop:1 #e6ebff);\n"
"    font-size: 20px;\n"
"    border: none;\n"
"    border-bottom: 1px solid gray;\n"
"    padding: 5px;\n"
"}\n"
"\n"
"#loginframe{\n"
"    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #b8c8ff, stop:1 #e6ebff);\n"
"    border: 1px solid gray;\n"
"    padding: 10px;\n"
"    border-radius: 25px;\n"
"}\n"
""));
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        verticalLayout = new QVBoxLayout(centralwidget);
        verticalLayout->setObjectName("verticalLayout");
        titlelabel = new QLabel(centralwidget);
        titlelabel->setObjectName("titlelabel");

        verticalLayout->addWidget(titlelabel);

        stackedWidget = new QStackedWidget(centralwidget);
        stackedWidget->setObjectName("stackedWidget");
        chatPage = new QWidget();
        chatPage->setObjectName("chatPage");
        verticalLayout_2 = new QVBoxLayout(chatPage);
        verticalLayout_2->setObjectName("verticalLayout_2");
        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName("horizontalLayout");
        roomtextEdit = new QTextEdit(chatPage);
        roomtextEdit->setObjectName("roomtextEdit");

        horizontalLayout->addWidget(roomtextEdit);

        userlistWidget = new QListWidget(chatPage);
        userlistWidget->setObjectName("userlistWidget");
        userlistWidget->setMaximumSize(QSize(120, 16777215));

        horizontalLayout->addWidget(userlistWidget);


        verticalLayout_2->addLayout(horizontalLayout);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName("horizontalLayout_2");
        saylineEdit = new QLineEdit(chatPage);
        saylineEdit->setObjectName("saylineEdit");

        horizontalLayout_2->addWidget(saylineEdit);

        sendButton = new QPushButton(chatPage);
        sendButton->setObjectName("sendButton");

        horizontalLayout_2->addWidget(sendButton);

        loginoutButton = new QPushButton(chatPage);
        loginoutButton->setObjectName("loginoutButton");

        horizontalLayout_2->addWidget(loginoutButton);


        verticalLayout_2->addLayout(horizontalLayout_2);

        stackedWidget->addWidget(chatPage);
        loginPage = new QWidget();
        loginPage->setObjectName("loginPage");
        loginframe = new QFrame(loginPage);
        loginframe->setObjectName("loginframe");
        loginframe->setGeometry(QRect(110, 90, 261, 111));
        loginframe->setFrameShape(QFrame::Shape::StyledPanel);
        loginframe->setFrameShadow(QFrame::Shadow::Raised);
        formLayoutWidget = new QWidget(loginframe);
        formLayoutWidget->setObjectName("formLayoutWidget");
        formLayoutWidget->setGeometry(QRect(20, 10, 221, 61));
        formLayout = new QFormLayout(formLayoutWidget);
        formLayout->setObjectName("formLayout");
        formLayout->setContentsMargins(0, 0, 0, 0);
        serverAddressEdit = new QLineEdit(formLayoutWidget);
        serverAddressEdit->setObjectName("serverAddressEdit");

        formLayout->setWidget(0, QFormLayout::ItemRole::FieldRole, serverAddressEdit);

        label_3 = new QLabel(formLayoutWidget);
        label_3->setObjectName("label_3");

        formLayout->setWidget(1, QFormLayout::ItemRole::LabelRole, label_3);

        usernameEdit = new QLineEdit(formLayoutWidget);
        usernameEdit->setObjectName("usernameEdit");

        formLayout->setWidget(1, QFormLayout::ItemRole::FieldRole, usernameEdit);

        label_2 = new QLabel(formLayoutWidget);
        label_2->setObjectName("label_2");

        formLayout->setWidget(0, QFormLayout::ItemRole::LabelRole, label_2);

        loginButton = new QPushButton(loginframe);
        loginButton->setObjectName("loginButton");
        loginButton->setGeometry(QRect(20, 80, 221, 24));
        stackedWidget->addWidget(loginPage);

        verticalLayout->addWidget(stackedWidget);

        MainWindow->setCentralWidget(centralwidget);

        retranslateUi(MainWindow);

        stackedWidget->setCurrentIndex(1);


        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "\350\201\212\345\244\251\345\256\244\345\256\242\346\210\267\347\253\257", nullptr));
        titlelabel->setText(QCoreApplication::translate("MainWindow", "\345\215\242\346\254\242\346\254\242\347\232\204\350\201\212\345\244\251\345\256\244", nullptr));
        sendButton->setText(QCoreApplication::translate("MainWindow", "\345\217\221\351\200\201", nullptr));
        loginoutButton->setText(QCoreApplication::translate("MainWindow", "\351\200\200\345\207\272", nullptr));
        label_3->setText(QCoreApplication::translate("MainWindow", "\346\230\265\347\247\260\357\274\232", nullptr));
        label_2->setText(QCoreApplication::translate("MainWindow", "\346\234\215\345\212\241\345\231\250\345\234\260\345\235\200\357\274\232", nullptr));
        loginButton->setText(QCoreApplication::translate("MainWindow", "\347\231\273\345\275\225\350\201\212\345\244\251\345\256\244", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
