#ifndef PAYMANAGE_H
#define PAYMANAGE_H

#include <QWidget>
#include <QSqlTableModel>
#include <QButtonGroup>
#include <QMessageBox>
#include <QSqlError>

namespace Ui {
class PayManage;
}
//缴费管理类，公有继承QWidgets
//使用UI设计师设计界面
class PayManage : public QWidget
{
    Q_OBJECT

public:
    explicit PayManage(QWidget *parent = 0);
    ~PayManage();

private slots:
    void on_squreBtn_clicked();     //“查询”按钮槽函数
    void on_payConfirmBtn_clicked();//“确认支付”按钮槽函数
    void on_pushButton_clicked();   //“缴费”按钮槽函数

private:
    Ui::PayManage *ui;
    QSqlTableModel *payModel;    //创建SQL表格模型指针
    QButtonGroup *payStatusGroup;//单选按键组
};

#endif // PAYMANAGE_H
