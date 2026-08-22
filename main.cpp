#include "logindialog.h"
#include <QApplication>

//软件入口函数main()
int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    /************************连接SQLite数据库************************
     *  QT支持的数据库种类很多，我们本项目使用的是"SQLite 3.4.4"数据库版本，
     *根据QT提供的数据库插件，我们可以使用"QSQLITE"驱动，完成数据库编辑。
     *  这里，我们使用addDatabase()函数完成驱动启动，其中第一个参数指定
     * 数据库类型为"QSQLITE"类型，第二个指定数据库连接名，这里使用默认形式，
     * 函数返回一个QSqlDatabase类的实例db，我们可以通过db完成数据库的一
     * 些连接信息，例如数据库名、主机名、用户名和密码等。
     *  这里使用了函数addDatabaseName()完成数据库名（或数据库文件）的绑定，
     * 此处为"IntelligentCommunity.db"，该文件存放于工程主目录下，当然，
     * 也可以通过绝对路径方式，指定其他的位置的数据库文件。
     ***************************************************************/
    QSqlDatabase db=QSqlDatabase::addDatabase("QSQLITE");
    //db.setDatabaseName("D:/sqlitestudio/IntelligentCommunity.db");
    db.setDatabaseName("IntelligentCommunity.db");

    if(db.open())//连接好的数据库，调用open()函数打开
    {

        LoginDialog w;  //构建登录界面对话框
        w.show();       //登陆界面对话框显示
        return a.exec();//进入应用事件循环
    }
    else         //数据库打开失败
    {
         /************************连接SQLite数据库*********************
         *  使用QMessageBox类的information()函数，生成一个信息对话框，标题
         *为"提示"，对话框内容为"系统载入数据库失败，无法运行",并添加一个
         * "YES"按钮。
         *************************************************************/
        QMessageBox::information(NULL,"提示","系统载入数据库失败，无法运行",
                                 QMessageBox::Yes);
    }
    return 0;
}
