#ifndef ISSUEINFO_H
#define ISSUEINFO_H

#include <QWidget>
#include <QSqlTableModel>
#include <QSqlRecord>
#include <QMessageBox>
#include <QDateTime>
#include <QDebug>

namespace Ui {
class IssueInfo;
}

//故障保修类，共有继承QWidget
//使用UI设计师完成界面创建
class IssueInfo : public QWidget
{
    Q_OBJECT

public:
    explicit IssueInfo(QWidget *parent = 0);
    ~IssueInfo();
    void setUserName(const QString strName);    //报修人名设置函数
private slots:
    void on_issueConfirmBtn_clicked();  //“提交”按键槽函数
    void on_issueReturnBtn_clicked();   //“返回”按键槽函数

private:
    Ui::IssueInfo *ui;
    QSqlTableModel *issueModel; //创建SQL表格模型对象指针
    QString m_strUserName;      //存储报修人名
};

#endif // ISSUEINFO_H
