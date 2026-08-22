#include "carstationinfo.h"
#include "ui_carstationinfo.h"
/*********默认构造函数*********************************************************************/
CarStationInfo::CarStationInfo(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::CarStationInfo)
{
    ui->setupUi(this);

    typeRadioGroup=new QButtonGroup(this);                  //创建“车位类型”单选按键组对象
    typeRadioGroup->addButton(ui->carStationUpRadioBtn,0);  //“地上”类型为编号0
    typeRadioGroup->addButton(ui->carStationDownRadioBtn,1);//“地下”类型为编号1
    ui->carStationUpRadioBtn->setChecked(true);             //设置“地上”按键默认选中

    largeRadioGroup=new QButtonGroup(this);                 //创建“车位大小”单选按键组对象
    largeRadioGroup->addButton(ui->carStationLargeRadioBtn,0);
    largeRadioGroup->addButton(ui->carStationSmallRadioBtn,1);
    ui->carStationLargeRadioBtn->setChecked(true);

    electRadioGroup=new QButtonGroup(this);                 //创建“能否充电”单选按键组对象
    electRadioGroup->addButton(ui->carStationEnableRadioBtn,0);
    electRadioGroup->addButton(ui->carStationDisableRadioBtn,1);
    ui->carStationDisableRadioBtn->setChecked(true);

    rentRadioGRroup=new QButtonGroup;                       //创建“车位状态”单选按键组对象
    rentRadioGRroup->addButton(ui->carStationWaitRentRadioBtn);
    rentRadioGRroup->addButton(ui->carStationRentedRadioBtn);
    ui->carStationWaitRentRadioBtn->setChecked(true);


    carStationModel=new QSqlTableModel(this);   //创建SQL表格模型对象
    carStationModel->setTable("carstation");    //连接数据库表“carstation”
    carStationModel->setEditStrategy(QSqlTableModel::OnManualSubmit);//设置编辑模式
    //carStationModel->removeColumns(5,5);/*?*/
    //connect(this,SIGNAL(EmitDataChanged()),,SLOT(refreshTableViewSlot()));

}

CarStationInfo::~CarStationInfo()
{
    delete ui;
}
/*********《槽函数》“确认”按键处理函数*********************************************************************/
void CarStationInfo::on_addCarStationConfirmBtn_clicked()
{
    if(!this->judgeEmpty())
        return;
    carStationModel->select();
    int i;
    for(i=0;i<carStationModel->rowCount();i++)
    {
        if(carStationModel->data(carStationModel->index(i,0)).toString()==ui->carStationNumLineEdit->text())
        {
            break;
        }
    }
    if(i!=carStationModel->rowCount())
    {
        QMessageBox::information(this,"提示","该车位信息已经存在",QMessageBox::Yes);
        this->clearAll();
        return;
    }
    QSqlRecord record=carStationModel->record();
    record.setValue("carnum",ui->carStationNumLineEdit->text());
    record.setValue("type",typeRadioGroup->checkedId());
    record.setValue("large",largeRadioGroup->checkedId());
    record.setValue("electric",electRadioGroup->checkedId());
    record.setValue("ownername",electRadioGroup->checkedId());

    carStationModel->insertRecord(-1,record);
    if(carStationModel->submitAll())
    {
        QMessageBox::information(this,"提示","车位信息添加成功",QMessageBox::Yes);
        this->clearAll();
    }
}
/*********《槽函数》“返回”按键处理函数*********************************************************************/
void CarStationInfo::on_addCarStationReturnBtn_clicked()
{
    if(ui->carStationNumLineEdit->text().isEmpty())
    {
        //emit EmitWorkerChanged();
        this->hide();
        return;

    }
    if(QMessageBox::question(this,"提示","尚未保存，是否退出",QMessageBox::Yes|QMessageBox::No)==QMessageBox::Yes)
    {
        //emit EmitToTeacherManage();
        this->hide();
        carStationModel->select();
        //刷新tableview
    }
}
/*********判断是否为空处理函数*********************************************************************/
bool CarStationInfo::judgeEmpty()
{
    if(ui->carStationNumLineEdit->text().isEmpty()&&(typeRadioGroup->checkedId()==-1))
    {
        QMessageBox::warning(this,"警告","车位信息不能为空",QMessageBox::Yes);
        return false;
    }
    else
        return true;
}
/*********清除所有用户输入内容函数*********************************************************************/
void CarStationInfo::clearAll()
{
    ui->carStationNumLineEdit->clear();
}

