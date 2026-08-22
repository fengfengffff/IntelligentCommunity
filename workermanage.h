#ifndef WORKERMANAGE_H
#define WORKERMANAGE_H

#include <QMainWindow>
#include <QTableView>
#include <QSqlTableModel>
#include <QLabel>
#include <QDebug>
#include <QSqlError>
#include <QString>
#include "ownerinfo.h"
#include "houseinfo.h"
#include "carstationinfo.h"
#include "workerfree.h"
#include "setowner.h"
#include "pricemanage.h"
#include "paymanage.h"

namespace Ui {
class WorkerManage;
}
//工作人员工作窗口类，公有继承自QMainWindow类
//工作加窗口，使用UI编辑器，构建整个UI界面。
class WorkerManage : public QMainWindow
{
    Q_OBJECT

public:
    explicit WorkerManage(QWidget *parent = 0);
    ~WorkerManage();

private:
    Ui::WorkerManage *ui;

    QLabel *lable;              //创建标签对象的一个指针
    QTableView *workerTableView;//创建表格试图对象的一个指针
    QSqlTableModel *workerModel;//创建SQL表格模型的一个指针

    /********以下指针均为各种界面对象的指针，用于打开一个界面************/
     OwnerInfo *ownerInfo;          //创建业主登记对象的一个指针
     HouseInfo *houseInfo;          //创建房产登记对象的一个指针
     CarStationInfo *carStationInfo;//创建录入车位信息对象的一个指针
     PriceManage *pricemanage;      //创建价格维护对象的一个指针
     PayManage *paymanage;          //创建缴费对象的一个指针象指针

     WorkerFree *workFree;          //创建请假对象的一个指针
     SetOwner *owner;
     /*******************************************************************/

    /****指示用户进行的操作，不同取值含义不同，如下：*******************
     -------------------------------------------------------
     |  workerManageStatus   |          含义               |
     -------------------------------------------------------
     |         0             |        系统初次进入         |
     |         1             |     已经查询过业主信息      |
     |         2             |     已经查询过车位信息      |
     |         3             |     已经查询过故障信息      |
     |         4             |     已经创建了请假          |
     |         5             |     已经查询月度出勤信息    |
     -------------------------------------------------------
     * ****************************************************************/

    int workerManageStatus;


    void delCurRow();   //删除当前行
    void alterCurRow(); //修改当前行
    void setTableHead();//设置当前行


signals:
    //void EmitToManagerManage();
    void EmitOwnerChanged();

private slots:

    void showOwnerSlot();   //业主查询槽函数
    void addOwnerSlot();    //成员登记槽函数
    void alterOwnerSlot();  //业主修改槽函数
    void delOwnerSlot();    //删除业主槽函数
    void addHouseSlot();    //房产登记槽函数

    void showCarStationSlot();      //查看车位信息槽函数
    void addCarStationSlot();       //录入车位信息槽函数
    void alterCarStationSlot();     //修改车位信息槽函数
    void delCarStationSlot();       //删除车位信息槽函数
    void carStationRentActSlot();   //车位出租槽函数
    //void houseInfoSlot();

    void priceManageSlot(); //价格维护槽函数
    void payInfoSlot();     //缴费查询槽函数
    void paySlot();         //缴费槽函数

    void issueShowSlot();   //故障查询槽函数
    void issueRepairSlot(); //故障维修槽函数

    void freeSlot();        //请假槽函数
    void freeConfirmSlot(); //销假槽函数
    void attendSlot();      //月度出勤槽函数



    //void attendWorkerSlot();
    void refreshTableViewSlot();    //定义为空
};

#endif // WORKERMANAGE_H
