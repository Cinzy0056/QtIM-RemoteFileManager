#include <QApplication>
#include "server.h"
#include "operatedb.h"

int main(int argc, char *argv[])
{
    QApplication a(argc,argv);
    OperateDB::getInstance().connect();

    Server::getInstance().show();

    return a.exec();
}
