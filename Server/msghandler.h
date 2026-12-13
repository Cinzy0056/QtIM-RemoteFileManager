#ifndef MSGHANDLER_H
#define MSGHANDLER_H

#include "protocol.h"
#include "string.h"

#include <QFile>
#include <QString>


class MsgHandler
{
public:
    PDU* pdu;
    MsgHandler();
    PDU* handleRegist();
    PDU* handleLogin(QString& strLoginName);
    PDU* handleFindUser();
    PDU* handleOnlineUser();
    int handleAddjudgeAaddFriend(char caCurName,char caTarName);
    PDU* handleAdjudgeAddFriend();
    PDU* handleAgreeAddFriend();
    PDU* handleUpdataFriend();
    PDU* handleDeleteFriend();
    void handleChat();
    QString m_strRootPath;
    PDU *handleMkdir();
    PDU *handleFlushFile();
    PDU *handleDelFile();
    PDU* handleRenameFile();
    PDU* handleInitUploadFile();
    PDU* handleDataUploadFile();
    QFile m_fUploadFile;
    qint64 m_iUploadTotal;
    qint64 m_iUploadReceived;

};

#endif // MSGHANDLER_H
