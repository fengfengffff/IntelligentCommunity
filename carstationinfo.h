#ifndef CARSTATIONINFO_H
#define CARSTATIONINFO_H

#include <QWidget>
#include <QSqlTableModel>
#include <QMessageBox>
#include <QSqlRecord>
#include <QDebug>
#include <QButtonGroup>


namespace Ui {
class CarStationInfo;
}
//车位信息登记类，共有继承自QWidget
//界面由UI设计师完成
class CarStationInfo : public QWidget
{
    Q_OBJECT

public:
    explicit CarStationInfo(QWidget *parent = 0);
    ~CarStationInfo();

private slots:
    void on_addCarStationConfirmBtn_clicked();  //“添加”按键槽函数
    void on_addCarStationReturnBtn_clicked();   //“返回”按键槽函数

private:
    Ui::CarStationInfo *ui;
    QSqlTableModel *carStationModel;//创建SQL表格模型指针
    QButtonGroup *typeRadioGroup;   //“车位类型”单选按键组指针
    QButtonGroup *largeRadioGroup;  //“车位大小”单选按键组指针
    QButtonGroup *electRadioGroup;  //“能否充电”单选按键组指针
    QButtonGroup *rentRadioGRroup;  //“车位状态”单选按键组指针

    bool judgeEmpty();  //判断工作人员输入是否为空
    void clearAll();    //清除工作人员所有输入内容

};

#endif // CARSTATIONINFO_H
