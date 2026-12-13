#include "client.h"
#include "file.h"
#include "index.h"
#include "reshandler.h"
#include <QMessageBox>
#include <QString>
#include <qmessagebox.h>
Reshandler::Reshandler()
{

}

void Reshandler::handleRegist()
{
    bool ret;
    memcpy(&ret,pdu->caData,sizeof(bool));
    if(ret){
        QMessageBox::information(&Client::getInstance(),"提示","注册成功");
    }else{
        QMessageBox::information(&Client::getInstance(),"提示","注册失败");
    }
}

void Reshandler::handleLogin()
{
    bool ret;
    memcpy(&ret,pdu->caData,sizeof(bool));
    if(ret){
        Index::getInstance().show();
        Index::getInstance().getFile()->flushFile();
        Index::getInstance().getFriend()->updateFriend();
        Client::getInstance().hide();
    }else{
        QMessageBox::information(&Client::getInstance(),"提示","登录失败");
    }
}

void Reshandler::handleFindUser()
{
    int ret;
    memcpy(&ret, pdu->caData, sizeof(int));

    if (ret == -1) {
        QMessageBox::information(&Client::getInstance(), "提示", "该用户不存在");
    } else if (ret == 0) {
        QMessageBox::information(&Client::getInstance(), "提示", "该用户不在线");
    } else if (ret == 1) {
        QMessageBox::information(&Client::getInstance(), "提示", "该用户在线");
    }
}

void Reshandler::handleOnlineUser()
{
    uint uiSize = pdu->uiMsgLen/32;
    QStringList slName;
    slName.clear();
    char caTmp[32] = {'\0'};
    for(uint i = 0;i<uiSize;i++){
        memcpy(caTmp,pdu->caMsg+32*i,32);
        slName.append(caTmp);
    }
    Index::getInstance().getFriend()->m_pOnlineUser->updateListWidget(slName);
}

void Reshandler::handleAdjudgeAddFriend()
{
    int ret;
    memcpy(&ret, pdu->caData, sizeof(int));

    if (ret == -1) {
        QMessageBox::information(&Index::getInstance(), "提示", "添加错误: 联系开发人员");
    } else if (ret == 0) {
        QMessageBox::information(&Index::getInstance(), "提示", "该用户不在线");
    } else if (ret == -2) {
        QMessageBox::information(&Index::getInstance(), "提示", "该用户已经是你的好友");
    }
}

void Reshandler::handleAdjudgeAddFriendResend()
{
    char caName[32] = {'\0'};
    memcpy(caName, pdu->caData, 32);
    int ret = QMessageBox::question(&Index::getInstance(), "添加好友", QString("是否同意 %1 的添加好友请求? ").arg(caName));
    if (ret!= QMessageBox::Yes) {
        return;
    }

    PDU* respdu = initPDU(0);
    memcpy(respdu->caData, pdu->caData, 64);
    respdu->uiType = ENUM_TYPE_AGREE_ADD_FRIEND_REQ;
    Client::getInstance().sendMsg(respdu);
}

void Reshandler::handleAgreeAddFriend()
{
    bool ret;
    memcpy(&ret,pdu->caData,sizeof(bool));
    if(ret){
        QMessageBox::information(&Client::getInstance(),"提示","添加好友成功");
    }else{
        QMessageBox::information(&Client::getInstance(),"提示","添加好友失败");
    }
}

void Reshandler::handleUpdateFriend()
{
    uint uiSize = pdu->uiMsgLen/32;
    QStringList slName;
    slName.clear();
    char caTmp[32] = {'\0'};
    for(uint i = 0;i<uiSize;i++){
        memcpy(caTmp,pdu->caMsg+32*i,32);
        slName.append(caTmp);
    }
    OnlineUser::getInstance().updateListWidget(slName);
}

void Reshandler::handleChat()
{
    Chat* c = Index::getInstance().getFriend()->m_pChat;
    if (c->isHidden()) {
        c->show();
    }

    char caCurName[32] = {'\0'};
    memcpy(caCurName, pdu->caData, 32);
    QString strChatMsg = QString("%1: %2").arg(caCurName).arg(pdu->caMsg);
    c->updateShow_TE(strChatMsg);
    c->m_strChatName = caCurName;
}

void Reshandler::handleMkdir()
{
    bool ret;
    memcpy(&ret, pdu->caData, sizeof(bool));

    if (ret) {
        QMessageBox::information(&Index::getInstance(), "提示", "创建文件夹成功");
    } else {
        QMessageBox::information(&Index::getInstance(), "提示", "创建文件夹失败");
    }
}

void Reshandler::handleFlushFile()
{
    int iCount = pdu->uiMsgLen/sizeof(FileInfo);
    qDebug() << "处理刷新文件的个数 handleFlushFile iCounr"<<iCount;
    QList<FileInfo *>pFileList;
    for (int i = 0; i<iCount ;i++){
        FileInfo* pFileInfo = new FileInfo;
        memcpy(pFileInfo,pdu->caMsg+i*sizeof(FileInfo),sizeof(FileInfo));
        pFileList.append(pFileInfo);
    }
    Index::getInstance().getFile()->updateFileList(pFileList);
}

void Reshandler::handleDelFile()
{
    bool ret;
    memcpy(&ret,pdu->caData,sizeof(bool));

    if(ret){
        Index::getInstance().getFile()->flushFile();

    }else{
        QMessageBox::information(&Index::getInstance(),"提示","删除失败");
    }
}

void Reshandler::handleRenameFile()
{
    bool ret;
    memcpy(&ret,pdu->caData,sizeof(bool));

    if(ret){
        Index::getInstance().getFile()->flushFile();

    }else{
        QMessageBox::information(&Index::getInstance(),"提示","重命名失败");
    }
}

void Reshandler::handleUplodeFile()
{
    void uploadFile();
}












