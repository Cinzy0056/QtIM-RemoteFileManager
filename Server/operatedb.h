#ifndef OPERATEDB_H
#define OPERATEDB_H

#include <QObject>
#include <QSqlDatabase>

class OperateDB : public QObject
{
    Q_OBJECT

public:
    static OperateDB& getInstance();
    void handleOffline(const QString& name);
    void connect();
    ~OperateDB();
    bool handleRegist(const char *caName,const char* caPwd);
    bool handleLogin(const char *caName, const char *caPwd);
    int handleFindUser(const char *caName);
    QStringList handleOnlineUser();
    int handleAddjudgeAddFriend(const char *caCurName,const char *caTarName);
    bool handleAgreeAddFriend(const char* caCurName,const char* caTarName);
    QStringList handleUpdateFriend(const char* caCurName);
    bool handleDeleteFriend(const char* strCurName,const char* strTarName);

private:
    explicit OperateDB(QObject *parent = nullptr);
    OperateDB(const OperateDB& instance) = delete;
    OperateDB& operator = (const OperateDB&) = delete;

    QSqlDatabase m_db;

signals:

};

#endif // OPERATEDB_H
