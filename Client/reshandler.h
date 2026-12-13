#ifndef RESHANDLER_H
#define RESHANDLER_H

#include "protocol.h"



class Reshandler
{
public:
    Reshandler();
    PDU* pdu;
    void handleRegist();
    void handleLogin();
    void handleFindUser();
    void handleOnlineUser();
    void handleAdjudgeAddFriend();
    void handleAdjudgeAddFriendResend();
    void handleAgreeAddFriend();
    void handleUpdateFriend();
    void handleChat();
    void handleMkdir();
    void handleFlushFile();
    void handleDelFile();
    void handleRenameFile();
    void handleUplodeFile();
};

#endif // RESHANDLER_H
