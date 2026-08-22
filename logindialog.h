#ifndef LOGINDIALOG_H
#define LOGINDIALOG_H

#include <QDialog>
#include <QMessageBox>
#include <QButtonGroup>
#include <QSqlQuery>
#include <QSqlTableModel>
#include <QSqlRecord>
#include <QDebug>
#include "managermanage.h"
#include "workermanage.h"
#include "ownermanage.h"

namespace Ui {
class LoginDialog;
}
//登录对话框LoginDialog类，公有继承自QDialog类
class LoginDialog : public QDialog
{
    Q_OBJECT

public:
    /***************explicate关键字********************
     *   explicate是C++语言关键字，用于组织函数的隐式转换
     * 调用。使用此关键词的构造函数，就不能再隐式转换中
     * 使用了。
     *   在C++中，一个带参构造函数有两个作用，第一个充当
     * 构造器；第二个是默认且隐含的类型转换操作符。为了
     * 避免构造错误，很多时候我们需要禁止。
     * ************************************************/
    explicit LoginDialog(QWidget *parent = 0);  //构造函数
    ~LoginDialog();     //析构函数
    void clearAll();    //清除窗口用户输入内容函数
    bool judgeEmpty();  //判断用户输入内容是否为空函数

private:
    Ui::LoginDialog *ui;
    /***************主界面*****************************
     *  从登录对话框进入的界面，就三种，分别是管理员界面、
     *工作人员界面和用户界面，不同身份登陆不同的系统界面，
     *完成不同的应用功能。
     *************************************************/
    //定义指向 管理界面类对象 的指针manager
    ManagerManage *manager;
    //定义指向 工作人员界面类对象 的指针worker
    WorkerManage *worker;
    //定义指向 业主界面类对象 的指针owner
    OwnerManage *owner;
    /*定义按键组指针radioGroup，指向登陆对话框中，
     *由管理者、工作人员和用户共同组成的按键组**/
    QButtonGroup *radioGroup;
    QSqlTableModel *model;

signals:
    void toManagerManage(QString,QString);
    void toWorkerManage(QString,QString);
    void toOwnerManage(QString,QString);

private slots:
    void exitbtnSlot(); //退出按键按下信号触发的槽函数
    void loginbtnSlot();//登录按键按下信号触发的槽函数

};

#endif // LOGINDIALOG_H
