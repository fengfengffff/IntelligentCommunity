#ifndef INITSYSTEM_H
#define INITSYSTEM_H

#include <QWidget>

namespace Ui {
class initSystem;
}

//系统初始化窗口类，公有继承自QWidget类
//该添加窗口，使用UI编辑器，构建整个UI界面。
class initSystem : public QWidget
{
    Q_OBJECT

public:
    explicit initSystem(QWidget *parent = 0);
    ~initSystem();

private slots:
    void on_btnCarInit_clicked();   //初始化车位信息槽函数
    void on_btnIssue_clicked();     //初始化维修信息槽函数
    void on_btnPrice_clicked();     //初始化收费标准槽函数
    void on_btnPriceRecord_clicked();//初始化收费记录槽函数
    void on_btnFree_clicked();      //初始化请假记录槽函数

private:
    Ui::initSystem *ui;
};

#endif // INITSYSTEM_H
