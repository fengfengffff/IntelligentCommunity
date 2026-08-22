#ifndef APPLYCARSTATION_H
#define APPLYCARSTATION_H

#include <QWidget>
#include <QSqlTableModel>
#include <QMessageBox>
#include <QSqlRecord>
#include <QDebug>
#include <QButtonGroup>

namespace Ui {
class ApplyCarStation;
}
//业主车位申请类，共有继承QWidgets
//使用UI设计师完成界面设计
class ApplyCarStation : public QWidget
{
    Q_OBJECT

public:
    explicit ApplyCarStation(QWidget *parent = 0);
    ~ApplyCarStation();

private slots:
    void on_applyCarStationConfirmBtn_clicked();    //“申请”按键槽函数
    void on_applyCarStationReturnBtn_clicked();     //“返回”按键槽函数

private:
    Ui::ApplyCarStation *ui;
    QSqlTableModel *myCarStationModel;  //创建SQL表格模型对象指针
    QButtonGroup *typeRadioGroup;   //创建“车位类型”按键组对象指针
    QButtonGroup *largeRadioGroup;  //创建“车位大小”按键组对象指针
    QButtonGroup *electRadioGroup;  //创建“能否充电”按键组对象指针
    //QButtonGroup *rentRadioGRroup;

};

#endif // APPLYCARSTATION_H
