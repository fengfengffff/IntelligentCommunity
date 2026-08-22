#include "workerfree.h"
#include "ui_workerfree.h"

/*********员工请假类WorkerFree构造函数*******************************************************/
WorkerFree::WorkerFree(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::WorkerFree)
{
    ui->setupUi(this);

    workerFreeModel=new QSqlTableModel(this);               //创建SQL表格模型对象
    workerFreeModel->setEditStrategy(QSqlTableModel::OnManualSubmit);//设置编辑模式

    freeInfoRadioGroup=new QButtonGroup(this);              //创建按键组对象
    freeInfoRadioGroup->addButton(ui->attendRadioButton,0); //添加单选按钮“出勤”，序号为0
    freeInfoRadioGroup->addButton(ui->freeRadioButton,1);   //添加单选按钮“请假”，序号为1
    ui->attendRadioButton->setChecked(true);                //设置默认单选按键为“出勤”

    QDateTime time = QDateTime::currentDateTime();          //获取当前系统时间
    QString str = time.toString("yyyy-MM-dd hh:mm:ss");     //格式化
    ui->freeTimeLineEdit->setText(str);                     //设置界面中“当前时间”默认内容为系统时间

    ui->freeTextLineEdit->hide();   //默认隐藏“请假事由”文本编辑行
    ui->label_3->hide();            //默认隐藏标签

}
/*********员工请假类WorkerFree析构函数*******************************************************/
WorkerFree::~WorkerFree()
{
    delete ui;
}
/*********《槽函数》“提交”按键函数*******************************************************/
void WorkerFree::on_workerFreeBtn_clicked()
{
    if(!this->judgeEmpty())             //判断员工输入是否为空
        return;
    workerFreeModel->setTable("worker");//设置连接的数据库表为“worker”
    workerFreeModel->select();          //启动查询
    int i,j=0;      //i用于设置for循环变量，j=1表示检索到员工，j=0表示为检索到员工
    for(i=0;i<workerFreeModel->rowCount();i++)
    {
        if(workerFreeModel->data(workerFreeModel->index(i,0)).toString()==  //查询表中所有行
                ui->workerNameLineEdit->text())
        {
           j=1;     //表中发现对应员工
           break;   //退出for循环
        }
        else        //表中未发现员工
            j=0;
    }
    qDebug()<<i<<workerFreeModel->rowCount();   //输出表中行数

    if(j==0)    //如果未发现员工，输出警告信息
    {
        QMessageBox::information(this,"提示","不存在此员工信息",QMessageBox::Yes);
        this->clearAll();
        return;
    }

    workerFreeModel->setTable("workerattend");  //设置连接表为“workerattend”
    QSqlRecord record=workerFreeModel->record();//获取一个空记录
    record.setValue("workernum",ui->workerNameLineEdit->text());    //workernum填充数据
    if(freeInfoRadioGroup->checkedId()==0)      //判断单选按键为“出勤”
    {
        record.setValue("workfree","出勤");     //workfree填充数据
        record.setValue("freetime",ui->freeTimeLineEdit->text());
    }
    else                                        //判断单选按键为“请假”
    {
        record.setValue("workfree","请假");     //workfree填充数据
        record.setValue("freetime",ui->freeTimeLineEdit->text());   //freetime填充数据
        record.setValue("freetext",ui->freeTextLineEdit->text());   //freetext填充数据
        record.setValue("freestatus","未批准");
    }

    workerFreeModel->insertRecord(-1,record);   //首行添加数据
    if(workerFreeModel->submitAll())            //提交数据
    {
        QMessageBox::information(this,"提示","提交成功",QMessageBox::Yes);
        this->clearAll();   //提交成功，清除所有
    }
    else
    {
        QMessageBox::information(this,"提示","提交失败",QMessageBox::Yes);
        this->clearAll();   //提交失败，清除所有
    }

}
/*********《槽函数》“返回”按键函数*******************************************************/
void WorkerFree::on_workerFreeReturnBtn_clicked()
{
    if(ui->workerNameLineEdit->text().isEmpty()&&ui->freeTimeLineEdit->text().isEmpty())
    {
        this->hide();   //判断员工输入内容为空，则直接隐藏推出
        return;
    }
    else if(QMessageBox::question(this,"提示","是否取消提交",QMessageBox::Yes|QMessageBox::No)
            ==QMessageBox::Yes)
    {
        this->hide();   //员工输入了部分内容，提示是否取消，确认之后隐藏
    }
}
/*********《槽函数》“请假”单选按键函数*******************************************************/
void WorkerFree::on_freeRadioButton_clicked()
{
    ui->freeTextLineEdit->show();   //显示请假理由行编辑器
    ui->label_3->show();            //显示提示标签
}
/*********《槽函数》“出勤”单选按键函数*******************************************************/
void WorkerFree::on_attendRadioButton_clicked()
{
    ui->freeTextLineEdit->hide();   //隐藏请假理由行编辑器
    ui->label_3->hide();            //隐藏提示标签
}
/*********判断员工输入的内容是否为空函数*************************************************/
bool WorkerFree::judgeEmpty()
{
    if(ui->workerNameLineEdit->text().isEmpty())
    {
        QMessageBox::warning(this,"警告","请填写请假人员姓名",QMessageBox::Yes);
        return false;
    }
    else
        return true;
}
/*********清除员工输入的内容函数*******************************************************/
void WorkerFree::clearAll()
{
    ui->workerNameLineEdit->clear();
    ui->freeTextLineEdit->clear();
}
