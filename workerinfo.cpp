#include "workerinfo.h"
#include "ui_workerinfo.h"
/*********WorkerInfo类构造函数***********************************/
WorkerInfo::WorkerInfo(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::WorkerInfo)
{
    ui->setupUi(this);

    isManagerRadioGroup=new QButtonGroup;   //创建按键组,实现单选功能
    isManagerRadioGroup->addButton(ui->yesradioButton,0);//添加“是”按键，编号为0
    isManagerRadioGroup->addButton(ui->noradioButton,1); //添加“否”按键，编号为1
    ui->noradioButton->setChecked(true);    //设置“否”按键默认选中

    //设使用表格模型tablemodel实现与数据库交互
    model=new QSqlTableModel(this);
    //设置数据表名称为为“worker”
    model->setTable("worker");
    //设置编辑策略：数据改变先缓存，直到调用提交函数。
    model->setEditStrategy(QSqlTableModel::OnManualSubmit);
    //从"第5列"开始的"5列"数据
    model->removeColumns(5,5);/*?*/
}
/*********WorkerInfo类析构造函数***********************************/
WorkerInfo::~WorkerInfo()
{
    delete ui;
}
/*********“添加”按键实现函数*************************************/
void WorkerInfo::on_AddActBtn_clicked()
{
    if(!this->judgeEmpty()) //如果账号和密码有一个为空，则直接退出。
        return;
    model->select();    //数据库查询
    int i;  //用于for循环中，测试用户输入账户与数据表中账户是否一致。
    for(i=0;i<model->rowCount();i++)
    {
        //不断查询数据库中数据，调取表中第一列账户名，与用户输入账户名进行比较
        if(model->data(model->index(i,0)).toString()==ui->worknumlineEdit->text())
        {
            break;  //发现相同账户名，结束for循环
        }
    }
    //如果发现循环次数i小于数据表中总的数据条数，说明数据表中本来就有该账户
    if(i!=model->rowCount())
    {
        //弹出提示人员存在信息窗口
        QMessageBox::information(this,"提示","该人员已经存在",QMessageBox::Yes);
        this->clearAll();   //清除窗口内容
        return; //函数返回
    }
    QSqlRecord record=model->record();  //生成一个空的字段（空数据行）
    //将ui界面用户输入的“账号”、“密码”、“电话”内容，放到该空行的
    //workernum、workerpass、workerphone里面
    record.setValue("workernum",ui->worknumlineEdit->text());
    record.setValue("workerpass",ui->workpasslineEdit->text());
    record.setValue("workerphone",ui->workphonelineEdit->text());
    if(isManagerRadioGroup->checkedId()==0) //判断单选窗口选中的按键
    {
        //判断按键编号为0，表示按下“是”按键，则设置表中workertype字段
        //内容为“是”
        record.setValue("workertype","是");
    }
    else
    {
        record.setValue("workertype","否");
    }
    model->insertRecord(-1,record); //将新行数据插入到表的第一行
    if(model->submitAll())  //提交修改数据
    {
        //创建信息窗口，显示添加成功
        QMessageBox::information(this,"提示","工作人员添加成功",QMessageBox::Yes);
        this->clearAll();   //清除用户如输入的内容，准备添加新用户
    }
}
/*********“返回”按键实现函数*************************************/
void WorkerInfo::on_ReturnBtn_clicked()
{
    //如果“账户”“密码”“电话”都为空，关闭时就只退出收尾即可
    if(ui->worknumlineEdit->text().isEmpty()&&ui->workpasslineEdit->text().isEmpty()&&
       ui->workphonelineEdit->text().isEmpty())
    {
        emit EmitWorkerChanged();   //发送数据改变信号。---------------实际没有使用槽函数，改进？？？？
        this->hide();               //隐藏该窗口（关闭）
         qDebug("addworker");       //输出调试信息
        return;                     //程序返回
    }
    //如果还有用户输入的内容，创建询问窗口，让用户确认是否退出
    if(QMessageBox::question(this,"提示","尚未保存，是否退出",QMessageBox::Yes|QMessageBox::No)==QMessageBox::Yes)
    {
        //emit EmitToTeacherManage();
        this->hide();   //窗口隐藏（关闭）
    }
}
/*********判断用户输入内容是否为空函数******************************/
bool WorkerInfo::judgeEmpty()
{
    if(ui->worknumlineEdit->text().isEmpty())   //判断用户输入的“账号”内容是否为空
    {
        //内容为空，创建警告窗口，提示错误信息
        QMessageBox::warning(this,"警告","人员编号不能为空",QMessageBox::Yes);
        return false;
    }
    else if(ui->workpasslineEdit->text().isEmpty())//判断用户输入的“密码”是否为空
    {
        //内容为空，创建警告窗口，提示错误信息
        QMessageBox::warning(this,"警告","密码不能为空",QMessageBox::Yes);
        return false;
    }
    else//用户输入的“账号”和“密码”都有内容，则直接返回true
        return true;
}
/*********清除用户输入内容函数*************************************/
void WorkerInfo::clearAll()
{
    ui->worknumlineEdit->clear();   //清空用户输入的 用户名
    ui->workpasslineEdit->clear();  //清空用户输入的 登陆密码
    ui->workphonelineEdit->clear(); //清除用户输入的 电话
}
