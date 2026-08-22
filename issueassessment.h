#ifndef ISSUEASSESSMENT_H
#define ISSUEASSESSMENT_H

#include <QWidget>
#include <QDialog>

namespace Ui {
class issueAssessment;
}
//业主评价类，公有继承QDialod
//使用UI设计师完成界面设计
class issueAssessment : public QDialog
{
    Q_OBJECT

public:
    explicit issueAssessment(QWidget *parent = 0);
    ~issueAssessment();
    void setMessageIndex(QString strIndex);

private slots:
    void on_pushButton_2_clicked(); //“提交”按键槽函数
    void on_pushButton_clicked();   //“取消”按键槽函数

private:
    Ui::issueAssessment *ui;
    QString m_strIndex; //当前数据项索引
};

#endif // ISSUEASSESSMENT_H
