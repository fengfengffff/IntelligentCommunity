#ifndef OWNERPAYSELF_H
#define OWNERPAYSELF_H

#include <QWidget>

namespace Ui {
class ownerPaySelf;
}

//缴费类，公有继承QWidget
//使用UI设计师完成界面开发
class ownerPaySelf : public QWidget
{
    Q_OBJECT

public:
    explicit ownerPaySelf(QWidget *parent = 0);
    ~ownerPaySelf();
    bool  updateState(int nType);


private slots:
    void on_pushButton_clicked();   //“确认”按键槽函数
    void on_pushButton_2_clicked(); //“返回”按键槽函数

private:
    Ui::ownerPaySelf *ui;

    double getOwnerArrears(const QString &ownerName);
    bool hasPaid(const QString &ownerName, const QString &type);
};

#endif // OWNERPAYSELF_H
