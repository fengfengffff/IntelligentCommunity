#include <QMessageBox>
#include <QSqlQuery>
#include "issueassessment.h"
#include "ui_issueassessment.h"
/***************业主评价类issueAssessment构造函数******************************************************/
issueAssessment::issueAssessment(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::issueAssessment)
{
    ui->setupUi(this);
    m_strIndex = "";
}
/***************业主评价类issueAssessment析构函数******************************************************/
issueAssessment::~issueAssessment()
{
    delete ui;
}
/***************《槽函数》“提交”按键处理函数*********************************************************/
void issueAssessment::on_pushButton_2_clicked()
{
    if(m_strIndex.isEmpty())    //如果业主没有选择要评价的内容行
    {
        QMessageBox::warning(this, "提示", "请在上一个界面选中要评论的记录");
        return;
    }
    QString strInfo = ui->textEdit->toPlainText();  //返回文本编辑器内容
    if(strInfo.isEmpty())       //内容为空，输出提示
    {
        QMessageBox::warning(this, "提示", "请填写评价");
        return;
    }
    QSqlQuery query;        //创建SQL查询对象
    QString strSql = QString("update errorinfo set assessment = '%1' where errornum = '%2' ")
            .arg(strInfo).arg(m_strIndex);
    if(query.exec(strSql))  //执行更新语句
    {
        QMessageBox::warning(this, "提示", "评价成功");
        this->close();
    }
    else
    {
        QMessageBox::warning(this, "提示", "评价失败，请重新输入");
    }
    return;

}

/***************《槽函数》“取消”按键处理函数*********************************************************/
void issueAssessment::on_pushButton_clicked()
{
    this->close();
}
/***************获取当前索引函数*********************************************************/
void issueAssessment::setMessageIndex(QString strIndex)
{
    m_strIndex = strIndex;
}
