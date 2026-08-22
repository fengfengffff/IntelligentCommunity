#ifndef OWNERMANAGE_H
#define OWNERMANAGE_H

#include <QMainWindow>
#include <QTableView>
#include <QSqlTableModel>
#include <QSqlQuery>
#include <QSqlQueryModel>

#include "issueinfo.h"
#include "applycarstation.h"
#include "ownerpayself.h"
#include "issueassessment.h"

namespace Ui {
class OwnerManage;
}
//业主管理类，共有继承QMainWindow
//使用UI设计师设计界面
class OwnerManage : public QMainWindow
{
    Q_OBJECT

public:
    explicit OwnerManage(QWidget *parent = 0);
    ~OwnerManage();

private:
    Ui::OwnerManage *ui;
    //表预览
    QTableView *ownerTableView;     //创建表格预览对象指针
    QSqlQueryModel *ownerQueryModel;//创建SQL查询模型对象指针
    QSqlTableModel *ownerModel;     //创建SQL表格模型对象指针
    ApplyCarStation *applyCarStation;   //创建车位申请窗口对象指针
    ownerPaySelf *pPay;                 //创建自助缴费窗口对象指针
    IssueInfo *issue;                   //创建故障报修窗口对象指针
    issueAssessment *p;                 //创建用户评价窗口对象指针
    int ownerState;                     //业主是否查看维修进度，是=2

signals:
    //void EmitToManagerManage();
    void EmitOwnerChanged();

private slots:

    void on_applyCarStationAct_triggered(); //“车位申请”按钮槽函数
    void on_showcCarStationAct_triggered(); //“车位查看”按键槽函数
    void on_payShowAct_triggered();         //“缴费查询”按键槽函数
    void on_payAct_triggered();             //“自助缴费”按键槽函数
    void on_issueReportAct_triggered();     //“故障保修”按键槽函数
    void on_issueProcessAct_triggered();    //“故障进度”按键槽函数
    void on_issueEvaluateAct_triggered();   //“维修评价”按键槽函数

};

#endif // OWNERMANAGE_H
