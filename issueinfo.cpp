#include "issueinfo.h"
#include "ui_issueinfo.h"

/*********故障报修类IssueInfo构造函数***********************************************/
IssueInfo::IssueInfo(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::IssueInfo)
{
    ui->setupUi(this);

    issueModel=new QSqlTableModel(this);    //创建SQL表格模型对象
    issueModel->setEditStrategy(QSqlTableModel::OnManualSubmit);//设置编辑模式
    m_strUserName = ""; //初始化为空
}
/*********故障报修类IssueInfo析构函数***********************************************/
IssueInfo::~IssueInfo()
{
    delete ui;
}
/*********保修人名设置函数***********************************************************/
void IssueInfo::setUserName(const QString strName)
{
    m_strUserName = strName;
}
/*********《槽函数》“提交”按键处理函数***********************************************/
void IssueInfo::on_issueConfirmBtn_clicked()
{
    if(ui->issueReporterLineEdit->text().isEmpty()      //业主输入内容为空，则警告后，退出
            &&ui->issueReportMessTextEdit->toPlainText().isEmpty())
    {
        QMessageBox::warning(this,"警告","故障报修请填写完整",QMessageBox::Yes);
        return;
    }
    else
    {
         issueModel->setTable("errorinfo");         //设置连接数据表为“errorinfo”
         issueModel->select();                      //数据查询
         QSqlRecord record=issueModel->record();    //构建空数据
         record.setValue("errorowner",ui->issueReporterLineEdit->text());       //数据填充
         record.setValue("errormess",ui->issueReportMessTextEdit->toPlainText());
         record.setValue("ownername",m_strUserName);
         QDateTime time = QDateTime::currentDateTime();     //获取当前时间
         QString str = time.toString("yyyy-MM-dd hh:mm:ss");//格式话内容
         record.setValue("errortime",str);                  //数据填充
         record.setValue("errorState","申报");
         issueModel->insertRecord(-1,record);               //将数据record加到表errorinfo首行
         if(issueModel->submitAll())                        //提交数据
         {
             QMessageBox::information(this,"提示","故障报修成功",QMessageBox::Yes);

         }
         else
         {
              QMessageBox::information(this,"提示","故障报修失败，请重新填写",QMessageBox::Yes);
         }
             this->close();
    }
}
/*********《槽函数》“返回”按键处理函数函数***********************************************/
void IssueInfo::on_issueReturnBtn_clicked()
{
    this->hide();
}
