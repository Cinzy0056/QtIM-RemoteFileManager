#include "msghandler.h"
#include "mytcpserver.h"
#include "operatedb.h"
#include "protocol.h"
#include "server.h"
#include <QDebug>
#include <QDir>


MsgHandler::MsgHandler()
{

}

PDU *MsgHandler::handleRegist()
{
    char caName[32] = {'\0'};
    char caPwd[32] = {'\0'};
    memcpy(caName, pdu->caData, 32);
    memcpy(caPwd, pdu->caData+32, 32);
    qDebug() << "regist caName" << caName << "caPwd" << caPwd;
    bool res = OperateDB::getInstance().handleRegist(caName, caPwd);
    qDebug() << "regist res" << res;
    if (res) {
        QDir dir;
        bool ret = dir.mkdir(QString("%1/%2").arg(Server::getInstance().getRootPath()).arg(caName));
        qDebug() << "mkdir ret" << ret;
    }
    PDU* respdu = initPDU(0);
    respdu->uiType = ENUM_TYPE_REGIST_RES;
    memcpy(respdu->caData, &res, sizeof(bool));
    return respdu;
}

PDU *MsgHandler::handleLogin(QString &strLoginName)
{
    char caName[32] = {'\0'};
    char caPwd[32] = {'\0'};
    memcpy(caName, pdu->caData, 32);
    memcpy(caPwd, pdu->caData+32, 32);
    qDebug() << "login caName" << caName << "caPwd" << caPwd;
    bool res = OperateDB::getInstance().handleLogin(caName, caPwd);
    qDebug() << "login res" << res;
    if(res){
        strLoginName = caName;
    }
    PDU* respdu = initPDU(0);
    respdu->uiType = ENUM_TYPE_LOGIN_RES;
    memcpy(respdu->caData, &res, sizeof(bool));
    return respdu;
}

PDU *MsgHandler::handleFindUser()
{
    char caName[32] = {'\0'};
    memcpy(caName, pdu->caData, 32);
    qDebug() << "find user caName" << caName;
    int res = OperateDB::getInstance().handleFindUser(caName);
    qDebug() << "find user res" << res;
    PDU* respdu = initPDU(0);
    respdu->uiType = ENUM_TYPE_FIND_USER_RES;
    memcpy(respdu->caData, &res, sizeof(int));
    return respdu;
}

PDU *MsgHandler::handleOnlineUser()
{
    QStringList result = OperateDB::getInstance().handleOnlineUser();
    PDU* respdu = initPDU(result.size()*32);
    respdu->uiType = ENUM_TYPE_ONLINE_USER_RES;
    for(int i =0;i<result.size();i++){
        memcpy(respdu->caMsg+32*i,result[i].toStdString().c_str(),32);
    }
    return respdu;
}


PDU *MsgHandler::handleAdjudgeAddFriend()
{
    char caCurName[32] = {'\0'};
    char caTarName[32] = {'\0'};
    memcpy(caCurName, pdu->caData, 32);
    memcpy(caTarName, pdu->caData+32, 32);
    qDebug() << "当前登录用户（发起添加好友的用户）：" << caCurName << "被添加好友：" << caTarName;

    int res = OperateDB::getInstance().handleAddjudgeAddFriend(caCurName, caTarName);
    if (res == 1) {
        MyTcpServer::getInstance().resend(caTarName, pdu);
        return NULL;
    } else {
        PDU* respdu = initPDU(0);
        respdu->uiType = ENUM_TYPE_ADJUDGE_ADD_FRIEND_RES;
        memcpy(respdu->caData, &res, sizeof(int));
        return respdu;
    }
}

PDU *MsgHandler::handleAgreeAddFriend()
{
    char caCurName[32] = {'\0'};
    char caTarName[32] = {'\0'};
    memcpy(caCurName, pdu->caData, 32);
    memcpy(caTarName, pdu->caData+32, 32);
    qDebug() << "handleAgreeAddFriend caCurName" << caCurName << "caTarName" << caTarName;

    bool res = OperateDB::getInstance().handleAgreeAddFriend(caCurName, caTarName);
    qDebug() << "handleAgreeAddFriend res" << res;

    PDU* respdu = initPDU(0);
    respdu->uiType = ENUM_TYPE_AGREE_ADD_FRIEND_RES;
    memcpy(respdu->caData, &res, sizeof(bool));
    MyTcpServer::getInstance().resend(caCurName, respdu);
    return respdu;
}

PDU *MsgHandler::handleUpdataFriend()
{
    char caCurName[32] = {'\0'};
    memcpy(caCurName, pdu->caData, 32);
    qDebug()<<"当前刷新好友的账户是："<<caCurName;
    QStringList res = OperateDB::getInstance().handleUpdateFriend(caCurName);
    PDU* respdu = initPDU(res.size() * 32);
    respdu->uiType = ENUM_TYPE_UPDATE_FRIEND_RES;
    for(int i = 0; i < res.size(); i++){
        memcpy(respdu->caMsg + i * 32, res[i].toStdString().c_str(), 32);
    }
    return respdu;
}

PDU *MsgHandler::handleDeleteFriend()
{
    char caCurName[32] = {'\0'};
    char caTarName[32] = {'\0'};
    memcpy(caCurName, pdu->caData, 32);
    memcpy(caTarName, pdu->caData+32, 32);
    qDebug() << "删除好友：" << caCurName << caTarName;

    bool res = OperateDB::getInstance().handleDeleteFriend(caCurName, caTarName);
    qDebug() << "删除好友的res：" << res;

    PDU* respdu = initPDU(0);
    respdu->uiType = ENUM_TYPE_DELETE_FRIEND_RES;
    memcpy(respdu->caData, &res, sizeof(bool));
    return respdu;
}

void MsgHandler::handleChat()
{
    char caTarName[32] = {'\0'};
    memcpy(caTarName, pdu->caData+32, 32);
    qDebug() << "handleChat" << caTarName;
    MyTcpServer::getInstance().resend(caTarName, pdu);
}

PDU *MsgHandler::handleMkdir()
{
    QString strPath = QString("%1/%2").arg(pdu->caMsg)
                                      .arg(pdu->caData);
    qDebug() << "创建文件的路径 handleMkdir strPath"<<strPath;
    QDir dir;
    bool res = dir.mkdir(strPath);
    qDebug() << "创建文件的handleMkdir res"<<res;
    PDU* respdu = initPDU(0);
    respdu->uiType = ENUM_TYPE_MKDIR_RES;
    memcpy(respdu->caData,&res,sizeof(bool));
    return respdu;
}

PDU *MsgHandler::handleFlushFile()
{
    QDir dir(pdu->caMsg);

    QFileInfoList fileList = dir.entryInfoList(QDir::AllEntries | QDir::NoDotAndDotDot);

    qDebug() << "处理刷新文件 handleFlushFile 文件个数 fileList.size()"<<fileList.size();

    PDU* respdu = initPDU(fileList.size()*sizeof(FileInfo));

    respdu->uiType = ENUM_TYPE_FLUSH_FILE_RES;

    for (int i = 0;i<fileList.size();i++){
        FileInfo* pFileInfo = ((FileInfo*)respdu->caMsg) + i;

        if (fileList[i].isDir()){
            pFileInfo->uiType = 0;
        }else{
            pFileInfo->uiType = 1;
        }

        QString strFileName = fileList[i].fileName();
        memset(pFileInfo->caName, 0, 32);
        memcpy(pFileInfo->caName,strFileName.toStdString().c_str(),32);
        qDebug() << "文件名 strFileName"<<strFileName;
    }

    return respdu;
}

PDU *MsgHandler::handleDelFile()
{
    QString strPath = QString("%1/%2").arg(pdu->caMsg).arg(pdu->caData);
    qDebug() << "删除文件的路径 handleDelFile strPath" << strPath;

    bool res = false;
    QFileInfo info(strPath);
    if (info.isFile()) {
        // 普通文件用QFile删除
        res = QFile::remove(strPath);
    } else if (info.isDir()) {
        // 文件夹用QDir递归删除
        QDir dir(strPath);
        res = dir.removeRecursively();
    }

    qDebug() << "handleDelFile res" << res;
    PDU* respdu = initPDU(0);
    respdu->uiType = ENUM_TYPE_DEL_FILE_RES;
    memcpy(respdu->caData, &res, sizeof(bool));
    return respdu;
}

PDU *MsgHandler::handleRenameFile()
{
    char caOldName[32]={'\0'};
    char caNewName[32]={'\0'};
    memcpy(caOldName,pdu->caData,32);
    memcpy(caNewName,pdu->caData+32,32);
    qDebug() << "handleRenameFile caOldName"<<caOldName<<"caNewName"<<caNewName;
    QString strOldPath = QString("%1/%2").arg(pdu->caMsg).arg(caOldName);
    QString strNewpath = QString("%1/%2").arg(pdu->caMsg).arg(caNewName);

    QDir dir;
    bool res = dir.rename(strOldPath,strNewpath);
    qDebug()<<"handleRenameFile res"<<res;
    PDU* respdu = initPDU(0);
    respdu->uiType = ENUM_TYPE_RENAME_FILE_RES;
    memcpy(respdu->caData,&res,sizeof(bool));
    return respdu;
}

PDU *MsgHandler::handleInitUploadFile()
{
    char caFileName[32]={'\0'};
    m_iUploadTotal = 0;
    memcpy(caFileName,pdu->caData,32);
    memcpy(&m_iUploadTotal,pdu->caData+32,sizeof(qint64));
    QString strPath = QString("%1/%2").arg(pdu->caMsg).arg(caFileName);
    m_fUploadFile.setFileName(strPath);
    bool res = m_fUploadFile.open(QIODevice::WriteOnly);
    m_iUploadReceived = 0;
    PDU* respdu = initPDU(0);
    respdu->uiType = ENUM_TYPE_INIT_UPLOAD_FILE_RES;
    memcpy(respdu->caData,&res,sizeof(bool));
    return respdu;
}

PDU *MsgHandler::handleDataUploadFile()
{
    qint64 ret = m_fUploadFile.write(pdu->caMsg, pdu->uiMsgLen);
    if (ret < 0) {
        qDebug() << "handleDataUploadFile write error ret" << ret;
        return NULL;
    }
    m_iUploadReceived += pdu->uiMsgLen;
    if (m_iUploadReceived < m_iUploadTotal) {
        return NULL;
    }
    m_fUploadFile.close();
    PDU* respdu = initPDU(0);
    respdu->uiType = ENUM_TYPE_DATA_UPLOAD_FILE_RES;
    return respdu;
}









