#include "ownerinfo.h"
#include "ui_ownerinfo.h"
/********业主登记类OwnerInfo构造函数*******************************************/
OwnerInfo::OwnerInfo(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::OwnerInfo)
{
    ui->setupUi(this);
    //设置model实现与数据库交互
    model=new QSqlTableModel(this); //创建SQL连接
    model->setTable("houseowner");  //设置访问表为“houseowner”
    model->setEditStrategy(QSqlTableModel::OnManualSubmit); //设置数据库编辑模式
    model->removeColumns(5,5);      //移除当前列之后的5列数据

}
/********业主登记类OwnerInfo析构函数*******************************************/
OwnerInfo::~OwnerInfo()
{
    delete ui;
}
/********《槽函数》“确认”按键执行操作函数*************************************/
void OwnerInfo::on_ownerInfoConfirmBtn_clicked()
{
    if(!this->judgeEmpty()) //判断输入内容是否为空
        return;
    model->select();        //数据查询
    int i;
    for(i=0;i<model->rowCount();i++)    //循环检测所有行数据
    {
        //如果当前行的第一个数据与工作人员输入的新业主名字一致，则是重复登记，退出循环
        if(model->data(model->index(i,0)).toString()==ui->ownerNameLineEdit->text())
        {
            break;
        }
    }
    if(i!=model->rowCount())//如果检索到有重复的业主名，则退出本次操作，并警告
    {
        QMessageBox::information(this,"提示","该业主已经存在",QMessageBox::Yes);
        this->clearAll();   //清除所有输入内容
        return;
    }
    //如果没在数据库中检索到新的业主名，则可以进行添加操作
    QSqlRecord record=model->record();  //获取新行记录
    //将工作人员输入的名字写入数据库的“ownername”字段
    record.setValue("ownername",ui->ownerNameLineEdit->text());
    record.setValue("ownerpass",ui->ownerPassLineEdit->text());
    record.setValue("owneraddress",ui->ownerAddressLineEdit->text());
    record.setValue("ownerphone",ui->ownerPhoneLineEdit->text());

    model->insertRecord(-1,record); //向尾部添加新用户数据
    if(model->submitAll())          //提交修改
    {

        QMessageBox::information(this,"提示","业主添加成功",QMessageBox::Yes); //显示提示窗口
        this->clearAll();   //清除输入所有内容
    }
}
/********《槽函数》“返回”按键执行操作函数*************************************/
void OwnerInfo::on_ownerInfoReturnBtn_clicked()
{
    //如果窗口没有输入任何内容
    if(ui->ownerNameLineEdit->text().isEmpty()&&ui->ownerPhoneLineEdit->text().isEmpty()&&
            ui->ownerPassLineEdit->text().isEmpty()&&ui->ownerAddressLineEdit->text().isEmpty())
    {
        emit EmitWorkerChanged();//发送信号............................实际没用？？？？
        this->hide();            //隐藏窗口
        qDebug("addworker");     //输出调试信息
        return;                  //返回
    }
    //如果窗口内有部分输入的内容，打开提示窗口
    if(QMessageBox::question(this,"提示","尚未保存，是否退出",
                             QMessageBox::Yes|QMessageBox::No)==QMessageBox::Yes)
    {
        //emit EmitToTeacherManage();
        this->hide();   //隐藏窗口
    }
}
/********判断工作人员输入“姓名”和“密码”是否为空函数**********************/
bool OwnerInfo::judgeEmpty()
{
    if(ui->ownerNameLineEdit->text().isEmpty()) //如果工作人员输入的“姓名”内容为空
    {
        //输出警告信息
        QMessageBox::warning(this,"警告","业主姓名不能为空",QMessageBox::Yes);
        return false;
    }
    else if(ui->ownerPassLineEdit->text().isEmpty())//如果工作人员输入的“密码”内容为空
    {
        //输出警告信息
        QMessageBox::warning(this,"警告","业主密码不能为空",QMessageBox::Yes);
        return false;
    }
    else
        return true;
}
/********清除工作人员输入函数************************************************/
void OwnerInfo::clearAll()
{
    ui->ownerNameLineEdit->clear();     //清除工作人员输入的“姓名”内容
    ui->ownerPassLineEdit->clear();     //                  “密码”
    ui->ownerPhoneLineEdit->clear();    //                  “电话”
    ui->ownerAddressLineEdit->clear();  //                  “住址”
}
