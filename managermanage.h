#ifndef MANAGERMANAGE_H
#define MANAGERMANAGE_H

#include <QMainWindow>
#include <QToolBar>
#include <QMenu>
#include <QDebug>
#include <QAction>
#include <QTableView>
#include <QSqlTableModel>

#include <QSqlRecord>
#include <QString>
#include <QSize>
#include <QSqlError>

#include "workerinfo.h"


namespace Ui {
class ManagerManage;
}
//人事(管理员)管理窗口ManagerManage类，公有继承自QMainWindow类
//该人事管理窗口，使用纯代码方式，构建整个UI界面。
class ManagerManage : public QMainWindow
{
    Q_OBJECT

public:
    explicit ManagerManage(QWidget *parent = 0);    //构造函数
    ~ManagerManage();   //析构函数

private:
    Ui::ManagerManage *ui;

    //文本框
    //QPlainTextEdit *textEdit;

    //对数据的预览使用“表预览”。数据库操作模型使用“SQL表格模型”
    QTableView *tableView;
    QSqlTableModel *model;

    //定义两个菜单：“人事管理”和“系统参数”菜单
    QMenu *workerManageMenu;
    QMenu *systemParameterMenu;

    //定义两个工具栏：“人事管理”和“系统参数”工具栏
    QToolBar *workerManageToolBar;
    QToolBar *systemParameterToolBar;

    //定义了“人事管理”菜单栏下的菜单项：
    QAction *showWorkerAct; //查看人员
    QAction *addWorkerAct;  //添加人员
    QAction *alterWorkerAct;//修改人员
    QAction *delWorkerAct;  //删除人员
    QAction *freeConfirmAct;//员工请假
    QAction *freeApproveAct;//请假审批
    QAction *queryrAttendAct;//查看出勤

    //定义了“系统参数”菜单栏下的菜单项：
    //QAction *setParameterAct;
    QAction *initSystemAct; //系统初始化

    //工作人员信息
    WorkerInfo *workerInfo;
    /***程序执行状态标记位，不同数字表示含义不同****
     * status= 0 ，表示：初始化完成  查看人员菜单 *
     *       = 1 ，表示：查看人员菜单已点击       *
     *       = 2 ，表示：员工请假菜单项已点击     *
     *       = 3 ，表示：查看出勤菜单项已点击     *
    *********************************************/
    int status;

    //动作、工具、菜单栏
    void createMenus();     //创建菜单栏
    void createActions();   //创建菜单栏的菜单项
    void createToolBars();  //创建工具栏
    void alterCurRow();     //提交窗口数据到数据库
    void setTableHead();    //设置查询模型的字段，并显示


signals:
    //void EmitToManagerManage();
    void EmitWorkerChanged();//worker数据表内容修改信号

private slots:
    void test();            //测试函数，工程中并未使用
    void showWorkerSlot();  //“查看人员”菜单项的槽函数
    void addWorkerSlot();   //“添加人员”菜单项的槽函数
    void alterWorkerSlot(); //“修改人员”菜单项的槽函数
    void delWorkerSlot();   //“删除人员”菜单项的槽函数

    void freeWorkerSlot();  //“员工请假”菜单项的槽函数
    void freeConfirmSlot(); //“请假审批”菜单项的槽函数
    void attendWorkerSlot();//“查看出勤”菜单项的槽函数
    void refreshTableViewSlot(); //刷新数据显示
    void initSystemSlot();  //“系统初始化”菜单项的槽函数
};

#endif // MANAGERMANAGE_H
