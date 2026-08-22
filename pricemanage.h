#ifndef PRICEMANAGE_H
#define PRICEMANAGE_H

#include <QWidget>
#include <QSqlTableModel>
#include <QMessageBox>
#include <QSqlRecord>
#include <QDebug>

namespace Ui {
class PriceManage;
}
//价格维护窗口类，公有继承自QMainWindow类
//使用UI设计师完成设计
class PriceManage : public QWidget
{
    Q_OBJECT

public:
    explicit PriceManage(QWidget *parent = 0);
    ~PriceManage();

private slots:
    void on_priceConfirmBtn_clicked();  //“确认”按键槽函数
    void on_priceReturnBtn_clicked();   //“返回”按键槽函数

private:
    Ui::PriceManage *ui;
    QSqlTableModel *priceModel; //创建SQL表格模型指针

};

#endif // PRICEMANAGE_H
