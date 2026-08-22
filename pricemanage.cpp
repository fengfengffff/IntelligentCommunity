#include "pricemanage.h"
#include "ui_pricemanage.h"

/*********PriceManage类构造函数***************************************************/
PriceManage::PriceManage(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::PriceManage)
{
    ui->setupUi(this);

    priceModel=new QSqlTableModel(this);    //设置model实现与数据库交互
    priceModel->setTable("price");          //与数据库“price”表建立连接
    priceModel->setEditStrategy(QSqlTableModel::OnManualSubmit);
}
/*********PriceManage类析构函数***************************************************/
PriceManage::~PriceManage()
{
    delete ui;
}
/********《槽函数》“确认”按键处理函数*******************************************/
void PriceManage::on_priceConfirmBtn_clicked()
{
    if(ui->pmFreeLineEdit->text().isEmpty()&&ui->carStationFreeLineEdit->text().isEmpty()
            &&ui->repareFreeLineEdit->text().isEmpty())
    {
        QMessageBox::warning(this,"警告","请填写完整信息",QMessageBox::Yes);
        return;
    }
    priceModel->select();

    QSqlRecord record=priceModel->record();
    record.setValue("pmfree",ui->pmFreeLineEdit->text());
    record.setValue("carstationfree",ui->carStationFreeLineEdit->text());
    record.setValue("reparifree",ui->repareFreeLineEdit->text());

    priceModel->insertRecord(-1,record);
    if(priceModel->submitAll())
    {
        QMessageBox::information(this,"提示","价格信息修改成功",QMessageBox::Yes);
        ui->carStationFreeLineEdit->clear();
        ui->pmFreeLineEdit->clear();
        ui->repareFreeLineEdit->clear();
    }
    else
    {
        QMessageBox::information(this,"提示","价格信息修改失败，请重新输入",QMessageBox::Yes);
    }
}
/********《槽函数》“返回”按键处理函数*******************************************/
void PriceManage::on_priceReturnBtn_clicked()
{
    this->hide();
}
