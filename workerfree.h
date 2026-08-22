#ifndef WORKERFREE_H
#define WORKERFREE_H

#include <QWidget>
#include <QSqlQueryModel>
#include <QSqlTableModel>
#include <QMessageBox>
#include <QSqlRecord>
#include <QDebug>
#include <QDateTime>
#include <QString>
#include <QButtonGroup>

namespace Ui {
class WorkerFree;
}
//员工请假类，公有继承自QWidget
//界面由UI设计师完成设计
class WorkerFree : public QWidget
{
    Q_OBJECT

public:
    explicit WorkerFree(QWidget *parent = 0);
    ~WorkerFree();

private slots:
    void on_workerFreeBtn_clicked();        //“提交”按钮槽函数
    void on_workerFreeReturnBtn_clicked();  //“返回”按钮槽函数
    void on_freeRadioButton_clicked();      //“请假”按钮槽函数
    void on_attendRadioButton_clicked();    //“出勤”按钮槽函数

private:
    Ui::WorkerFree *ui;

    QSqlTableModel *workerFreeModel;    //创建SQL表格查询模型
    QButtonGroup *freeInfoRadioGroup;   //创建组合按键对象指针

    bool judgeEmpty();  //判断员工输入是否为空
    void clearAll();    //清除员工所有输入内容
};

#endif // WORKERFREE_H
