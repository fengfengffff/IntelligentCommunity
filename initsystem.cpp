#include <QMessageBox>
#include <QSqlQuery>
#include <QDebug>
#include "initsystem.h"
#include "ui_initsystem.h"

/*********initSystem类构造函数***********************************/
initSystem::initSystem(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::initSystem)
{
    ui->setupUi(this);
}
/*********initSystem类析构函数***********************************/
initSystem::~initSystem()
{
    delete ui;
}
/*********《槽函数》初始化车位信息槽函数***********************************/
void initSystem::on_btnCarInit_clicked()
{
    //创建警告信息提示窗口
    int ret = QMessageBox::warning(this, "提示", "确定是否要对系统进行初始化",
                                   QMessageBox::Yes | QMessageBox::No);
    if(QMessageBox::Yes == ret) //用户按下“Yes”按钮
    {
        QSqlQuery query;//创建数据库访问对象，并连接默认数据库
        //SQL命令，删除数据表中数据，但表（定义还在）
        QString strSql = "delete from carstation";
        query.exec(strSql); //执行SQL命令
    }
    else    //用户按下“No”按键
    {
        qDebug() << "取消系统初始化";
    }
}
/*********《槽函数》初始化故障维修记录槽函数***********************************/
void initSystem::on_btnIssue_clicked()
{
    int ret = QMessageBox::warning(this, "提示", "确定是否要对系统进行初始化",
                                   QMessageBox::Yes | QMessageBox::No);
    if(QMessageBox::Yes == ret)
    {
        QSqlQuery query;
        QString strSql = "delete from errorinfo";
        query.exec(strSql);
    }
    else
    {
        qDebug() << "取消系统初始化";
    }
}
/*********《槽函数》初始化收费标准槽函数***********************************/
void initSystem::on_btnPrice_clicked()
{
    int ret = QMessageBox::warning(this, "提示", "确定是否要对收费标准进行初始化",
                                   QMessageBox::Yes | QMessageBox::No);
    if(QMessageBox::Yes == ret)
    {
        QSqlQuery query;
        QString strSql = "delete from price";
        query.exec(strSql);
    }
    else
    {
        qDebug() << "取消系统初始化";
    }
}
/*********《槽函数》初始化收费记录槽函数***********************************/
void initSystem::on_btnPriceRecord_clicked()
{
    int ret = QMessageBox::warning(this, "提示", "确定是否要对收费记录进行初始化",
                                   QMessageBox::Yes | QMessageBox::No);
    if(QMessageBox::Yes == ret)
    {
        QSqlQuery query;
        QString strSql = "delete from priceRecord";
        query.exec(strSql);
    }
    else
    {
        qDebug() << "取消系统初始化";
    }
}
/*********《槽函数》初始化请假信息槽函数***********************************/
void initSystem::on_btnFree_clicked()
{
    int ret = QMessageBox::warning(this, "提示", "确定是否要对请假信息进行初始化",
                                   QMessageBox::Yes | QMessageBox::No);
    if(QMessageBox::Yes == ret)
    {
        QSqlQuery query;
        QString strSql = "delete from workerattend";
        query.exec(strSql);
    }
    else
    {
        qDebug() << "取消系统初始化";
    }
}
