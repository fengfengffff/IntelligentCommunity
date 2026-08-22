#include "logindialog.h"
#include "ui_logindialog.h"

/************登录对话框类LoginDialog的构造函数****************/
LoginDialog::LoginDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::LoginDialog)
{
    ui->setupUi(this);

    //新建一个按键组控件并赋值给radioGroup。父类为登录对话框
    radioGroup = new QButtonGroup(this);
    //添加“管理者”  按键，ID设置为0.
    radioGroup->addButton(ui->managerRadio,0);
    //添加“工作人员”按键，ID设置为1.
    radioGroup->addButton(ui->workerRadio,1);
    //添加“业主”    按键，ID设置为2.
    radioGroup->addButton(ui->ownerRadio,2);

    //为登录按钮和退出按钮的“按下信号”，设置对应槽函数。
    connect(ui->loginBtn,SIGNAL(clicked()),this,SLOT(loginbtnSlot()));
    connect(ui->exitBtn,SIGNAL(clicked()),this,SLOT(exitbtnSlot()));

}
/************登录对话框类LoginDialog的析构函数****************/
LoginDialog::~LoginDialog()
{
    delete ui;
}

/************《槽函数》登录窗口的用户登录操作*****************/
void LoginDialog::loginbtnSlot()
{
    if(!this->judgeEmpty()) //判断用户名和密码输入是否为空
    {
        ui->passwordLine->clear();  //有一个为空，则清除密码区内容
        return;
    }

    //输出当前身份按键的ID编号，管理者为0，工作人员为1，业主为2
    qDebug() << "radioGroup->checkedId() :" << radioGroup->checkedId();

    //判断身份为“管理员”登录
    if(radioGroup->checkedId()==0)
    {
        //创建数据库操作对象，操作的数据库为默认数据库
        QSqlQuery query;
        //使用位置绑定方式，将userLine账号内容放入select语句的？位置做替换
        query.prepare("select * from worker where workernum=?");
        query.addBindValue(ui->userLine->text().trimmed());
        query.exec();   //执行SQL语句，将用户输入名与数据库中一致的数据筛选出来。
        if(query.next())//select筛选的结果中，一直有数据取出
        {
            /*********worker表结构**********************************
             *  数据库中worker表共有4字段（列），从左向右依此表示为
             *  workernum   workerpass   workerphone   workertypr
             *   用户名        密码          电话       是/否管理员
             *******************************************************/
            //判断用户输入密码与数据库中该用户密码是否一致。是，进入执行语句
            if (query.value(1).toString() == ui->passwordLine->text())
            {
                //如果账户和密码正确，则判断一下，该账户是否是管理员账户
                if(query.value(3).toString()=="否")
                {
                    //虽然账户密码正确，但不是管理员账户，则输出警告窗口
                    QMessageBox::warning(this, tr("此用户非管理员"),
                                         tr("请选择合适权限用户登录"), QMessageBox::Ok);
                  return;
                 }
                //账号密码正确，且是管理员账户。则创建管理员登录窗口
                manager=new ManagerManage;   //创建管理员窗口
                manager->show();    //显示管理员窗口
                this->hide();       //隐藏当前登录对话框
                return;

            }
            //判断账号或密码不一致
            else
            {
                //输出警告窗口，提示账号或密码错误信息
                QMessageBox::warning(this, tr("账号密码错误"),
                                     tr("请输入正确的账号密码再登录！"), QMessageBox::Ok);
                ui->userLine->clear();    //清空用户在账户区输入内容
                ui->passwordLine->clear();//清空用户在密码区输入的内容
                ui->userLine->setFocus(); //将光标定位到用户名输入区
            }
        }
        else //select筛选的结果中，已经没有数据取出，则显示信息窗口，提示没有账号。
            QMessageBox::information(this,tr("提示"),tr("没有此账号！"),QMessageBox::Ok);
    }

    //判断是“工作人员”登录
    else if(radioGroup->checkedId()==1)
    {
        QSqlQuery query;
        query.prepare("select * from worker where workernum=?");
        query.addBindValue(ui->userLine->text());
        query.exec();
        if(query.next())
        {
            if (query.value(1).toString() == ui->passwordLine->text())
            {
                //创建工作人员登录窗口
                worker=new WorkerManage;
                worker->setWindowTitle(ui->userLine->text());
                worker->show();
                this->hide();
                return;
            }
            else
            {
                QMessageBox::warning(this, tr("账号密码错误"),
                                     tr("请输入正确的账号密码再登录！"), QMessageBox::Ok);
                ui->userLine->clear();
                ui->passwordLine->clear();
                ui->userLine->setFocus();
            }
        }
        else
            QMessageBox::information(this,tr("提示"),tr("没有此账号！"),QMessageBox::Ok);
    }

    //判断是业主登录
    else if(radioGroup->checkedId()==2)
    {
        QSqlQuery query;
        query.prepare("select * from houseowner where ownername=?");
        query.addBindValue(ui->userLine->text());
        query.exec();
        if(query.next())
        {
            if (query.value(1).toString() == ui->passwordLine->text())
            {

                //创建业主登录窗口
                owner=new OwnerManage;
                owner->setWindowTitle(ui->userLine->text());
                owner->show();
                this->hide();
                return;
            }
            else
            {
                QMessageBox::warning(this, tr("账号密码错误"),
                                     tr("请输入正确的账号密码再登录！"), QMessageBox::Ok);
                ui->userLine->clear();
                ui->passwordLine->clear();
                ui->userLine->setFocus();
            }
        }
        else
            QMessageBox::information(this,tr("提示"),tr("没有此账号！"),QMessageBox::Ok);
    }
    else
        QMessageBox::warning(this,"警告","请选择登录方式",QMessageBox::Yes);
}

/************《槽函数》关闭登录窗口**************************/
void LoginDialog::exitbtnSlot()
{
     this->close(); //关闭串口
}

/************清除登录窗口中用户输入的内容************/
void LoginDialog::clearAll()
{
    ui->userLine->clear();      //清除ui中"userLine"对象的数据内容
    ui->passwordLine->clear();  //清除密码
}
/************判断用户输入的内容是否为空**************/
bool LoginDialog::judgeEmpty()
{
    if(ui->userLine->text().isEmpty())  //如果用户名内容为空
    {
        //为登录对话框，创建警告窗口，内容为："用户名不能为空"
        QMessageBox::warning(this,"警告","用户名不能为空");
        return false;   //返回错误
    }
    if(ui->passwordLine->text().isEmpty())  //密码为空
    {
        QMessageBox::warning(this,"警告","密码不能为空");
        return false;
    }
    else    //如果用户名区域和密码区域都有内容，返回true
        return true;
}

