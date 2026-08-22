#ifndef HOUSEINFO_H
#define HOUSEINFO_H

#include <QWidget>
#include <QSqlTableModel>
#include <QMessageBox>
#include <QSqlRecord>
#include <QDebug>

namespace Ui {
class HouseInfo;
}
//房产信息登记类，共有继承QWidget
//界面由UI设计师完成设计
class HouseInfo : public QWidget
{
    Q_OBJECT

public:
    explicit HouseInfo(QWidget *parent = 0);
    ~HouseInfo();

private slots:
    void on_houseInfoConfirmBtn_clicked();  //“确认”按键槽函数
    void on_houserInfoReturnBtn_clicked();  //“返回”按键槽函数

private:
    Ui::HouseInfo *ui;

    QSqlTableModel *houseInfoModel; //创建SQL表格模型指针
    bool judgeEmpty();  //判断工作人员输入是否为空
    void clearAll();    //清除工作人员输入内容

};

#endif // HOUSEINFO_H
