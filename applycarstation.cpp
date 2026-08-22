#include "applycarstation.h"
#include "ui_applycarstation.h"

/*************车位申请类ApplyCarStation构造函数*********************************************************/
ApplyCarStation::ApplyCarStation(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::ApplyCarStation)
{
    ui->setupUi(this);
    typeRadioGroup=new QButtonGroup(this);      //创建“车位类型”按键组对象
    typeRadioGroup->addButton(ui->carStationUpRadioBtn,0);
    typeRadioGroup->addButton(ui->carStationDownRadioBtn,1);
    ui->carStationUpRadioBtn->setChecked(true); //设置默认选中按键

    largeRadioGroup=new QButtonGroup(this);     //创建“车位大小”按键组对象
    largeRadioGroup->addButton(ui->carStationLargeRadioBtn,0);
    largeRadioGroup->addButton(ui->carStationSmallRadioBtn,1);
    ui->carStationLargeRadioBtn->setChecked(true);

    electRadioGroup=new QButtonGroup(this);     //创建“能否充电”按键组对象
    electRadioGroup->addButton(ui->carStationEnableRadioBtn,0);
    electRadioGroup->addButton(ui->carStationDisableRadioBtn,1);
    ui->carStationDisableRadioBtn->setChecked(true);

    myCarStationModel=new QSqlTableModel(this);//创建SQL表格模型对象
    myCarStationModel->setTable("carstation"); //连接数据库表“carstation”
    myCarStationModel->setEditStrategy(QSqlTableModel::OnManualSubmit); //设置编辑模式
}
/*************车位申请类ApplyCarStation析构函数*********************************************************/
ApplyCarStation::~ApplyCarStation()
{
    delete ui;
}
/*************《槽函数》“申请”按键处理函数**********************************************************/
void ApplyCarStation::on_applyCarStationConfirmBtn_clicked()
{
    if(ui->carNumLineEdit->text().isEmpty()&&ui->nameLineEdit->text().isEmpty())    //如果业主输入内容空。则返回
        return;
    myCarStationModel->setTable("carstation");                          //连接数据库表“carstation”
    //构建过滤语句语句
    QString strFilter = QString("type = %1 and large = %2\
                                 and electric = %3 and ownername = ''\
                                 or ownername is null")
                        .arg(typeRadioGroup->checkedId())
                        .arg(largeRadioGroup->checkedId())
                        .arg(electRadioGroup->checkedId());
    qDebug() << "strFilter: " << strFilter;     //输出过滤条件
    myCarStationModel->setFilter(strFilter);    //设置过滤器
    myCarStationModel->select();                //数据查询
    if(0 == myCarStationModel->rowCount())      //如果没有检索到任何数据，弹出错误提示框
    {
        QMessageBox::information(this,"提示","没有查询到符合条件的车位",QMessageBox::Yes);
        return;
    }
    QSqlRecord record=myCarStationModel->record(0);         //获取空行记录，带有字段，但无数据
    record.setValue("ownername",ui->nameLineEdit->text());  //向空记录填充数据
    record.setValue("carnum",ui->carNumLineEdit->text());
    record.setValue("paystate","未缴费");
    myCarStationModel->setRecord(0, record);    //将数据record添加到表中首行
    if(myCarStationModel->submitAll())          //提交数据
    {
        QMessageBox::information(this,"提示","申请成功",QMessageBox::Yes);
        ui->nameLineEdit->clear();              //数据提交成功后，清除业主输入内容
        ui->carNumLineEdit->clear();
        this->close();                          //关闭窗口
    }
    else
    {
        QMessageBox::information(this,"提示","没有查询到符合条件的车位",QMessageBox::Yes);
    }
}
/*************《槽函数》“返回”按键处理函数**********************************************************/
void ApplyCarStation::on_applyCarStationReturnBtn_clicked()
{
    this->close();  //关闭当前窗口
}
