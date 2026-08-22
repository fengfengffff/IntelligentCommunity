#ifndef WORKERINFO_H
#define WORKERINFO_H

#include <QWidget>
#include <QDebug>
#include <QMessageBox>
#include <QSqlTableModel>
#include <QSqlRecord>
#include <QButtonGroup>
//#include "managermanage.h"

namespace Ui {
class WorkerInfo;
}
//工作人员信息添加窗口类，公有继承自QWidget类
//该添加窗口，使用UI编辑器，构建整个UI界面。
class WorkerInfo : public QWidget
{
    Q_OBJECT

public:
    explicit WorkerInfo(QWidget *parent = 0);
    ~WorkerInfo();


private slots:
    void on_AddActBtn_clicked();    //添加按键槽函数
    void on_ReturnBtn_clicked();    //返回按键槽函数

signals:
    void EmitWorkerChanged();

private:
    Ui::WorkerInfo *ui;
    QSqlTableModel *model;  //使用SQL表格模型操作数据库
    QButtonGroup *isManagerRadioGroup;//创建按键组指针

    bool judgeEmpty();  //判断用户输入的账号、密码是否为空
    void clearAll();    //清除界面用户输入的账号、密码和电话内容
};

#endif // WORKERINFO_H
