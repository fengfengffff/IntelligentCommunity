#ifndef OWNERINFO_H
#define OWNERINFO_H

#include <QWidget>
#include <QSqlTableModel>
#include <QMessageBox>
#include <QSqlRecord>
#include <QDebug>

namespace Ui {
class OwnerInfo;
}
//业主信息登记类，共有集成QWidget类。
class OwnerInfo : public QWidget
{
    Q_OBJECT

public:
    explicit OwnerInfo(QWidget *parent = 0);
    ~OwnerInfo();


private:
    Ui::OwnerInfo *ui;
    QSqlTableModel *model;  //SQL表格读写模型指针

    bool judgeEmpty();  //判断工作人员输入“姓名”和“密码”是否为空
    void clearAll();    //清除所有工作人员输入内容




signals:
    void EmitWorkerChanged();
private slots:
    void on_ownerInfoConfirmBtn_clicked();  //“确定”按键槽函数
    void on_ownerInfoReturnBtn_clicked();   //“返回”按键槽函数
};

#endif // OWNERINFO_H
