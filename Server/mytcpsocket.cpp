#include "mytcpsocket.h"
#include "mytcpserver.h"
#include "operatedb.h"
#include "protocol.h"
#include "msghandler.h"
#include <QDebug>

MyTcpSocket::MyTcpSocket()
{

    m_pmh = new MsgHandler;
}

MyTcpSocket::~MyTcpSocket()
{
    delete m_pmh;
}

void MyTcpSocket::recvMsg()
{
    qDebug() << "recvMsg 接受消息长度" << this->bytesAvailable();
    QByteArray data = this->readAll();
    buffer.append(data);
    while (buffer.size() >= int(sizeof (PDU))) {
        PDU* pdu = (PDU*)buffer.data();
        if (buffer.size() < int(pdu->uiTotalLen)) {
            break;
        }
        PDU* respdu = handleMsg(pdu);
        sendMsg(respdu);
        buffer.remove(0, pdu->uiTotalLen);
    }
}

PDU *MyTcpSocket::readPDU()
{
    qDebug() << "recvMsg 接受消息长度" << this->bytesAvailable();
    uint uiTotalLen = 0;
    this->read((char*)&uiTotalLen, sizeof(uint));
    uint uiMsgLen = uiTotalLen - sizeof(PDU);
    PDU* pdu = initPDU(uiMsgLen);
    this->read((char*)pdu + sizeof(uint), uiTotalLen - sizeof(uint));
    return pdu;
}

PDU *MyTcpSocket::handleMsg(PDU *pdu)
{
    if (pdu == NULL) {
        return NULL;
    }

    qDebug() << "handleMsg uiTotalLen" << pdu->uiTotalLen
             << "uiMsgLen" << pdu->uiMsgLen
             << "uiType" << pdu->uiType
             << "caData" << pdu->caData
             << "caData+32" << pdu->caData+32
             << "caMsg" << pdu->caMsg;

    m_pmh->pdu = pdu;
    PDU* respdu = NULL;

    switch(pdu->uiType){
    case ENUM_TYPE_REGIST_REQ: {
        respdu = m_pmh->handleRegist();
        break;
    }
    case ENUM_TYPE_LOGIN_REQ: {
        respdu = m_pmh->handleLogin(m_strLoginName);
        break;
    }
    case ENUM_TYPE_FIND_USER_REQ: {
        respdu = m_pmh->handleFindUser();
        break;
    }
    case ENUM_TYPE_ONLINE_USER_REQ: {
        respdu = m_pmh->handleOnlineUser();
        break;
    }
    case ENUM_TYPE_ADJUDGE_ADD_FRIEND_REQ:{
        respdu = m_pmh->handleAdjudgeAddFriend();
        break;
    }
    case ENUM_TYPE_AGREE_ADD_FRIEND_REQ:{
        respdu = m_pmh->handleAgreeAddFriend();
        break;
    }
    case ENUM_TYPE_UPDATE_FRIEND_REQ:{
        respdu = m_pmh->handleUpdataFriend();
        break;
    }
    case ENUM_TYPE_DELETE_FRIEND_REQ:{
        respdu = m_pmh->handleDeleteFriend();
        break;
    }
    case ENUM_TYPE_CHAT_REQ:{
        m_pmh->handleChat();
        respdu = nullptr;
        break;
    }
    case ENUM_TYPE_MKDIR_REQ:{
        respdu = m_pmh->handleMkdir();
        break;
    }
    case ENUM_TYPE_FLUSH_FILE_REQ:{
        respdu = m_pmh->handleFlushFile();
        break;
    }
    case ENUM_TYPE_DEL_FILE_REQ:{
        respdu = m_pmh->handleDelFile();
        break;
    }
    case ENUM_TYPE_RENAME_FILE_REQ:{
        respdu = m_pmh->handleRenameFile();
        break;
    }
    case ENUM_TYPE_INIT_UPLOAD_FILE_REQ:{
        respdu = m_pmh->handleInitUploadFile();
        break;
    }
    case ENUM_TYPE_DATA_UPLOAD_FILE_REQ:{
        respdu = m_pmh->handleDataUploadFile();
        break;
    }
    default:
        break;
    }

    return respdu;
}

void MyTcpSocket::sendMsg(PDU *pdu)
{
    if(pdu == nullptr) return;
    qDebug() << "sendMsg uiTotalLen" << pdu->uiTotalLen
             << "uiMsgLen" << pdu->uiMsgLen
             << "uiType" << pdu->uiType
             << "caData" << pdu->caData
             << "caData+32" << pdu->caData+32
             << "caMsg" << pdu->caMsg;
    write((char*)pdu, pdu->uiTotalLen);
    free(pdu);
    pdu = nullptr;
}

void MyTcpSocket::clientOffline()
{
    if(!m_strLoginName.isEmpty()){
        OperateDB::getInstance().handleOffline(m_strLoginName.toStdString().c_str());
    }
    MyTcpServer::getInstance().removeSocket(this);
}
