#ifndef MYTCPSOCKET_H
#define MYTCPSOCKET_H

#include "protocol.h"
#include "msghandler.h" // 必须包含 MsgHandler
#include <QObject>
#include <QTcpSocket>

class MyTcpSocket : public QTcpSocket
{
    Q_OBJECT
public:
    MyTcpSocket();
    ~MyTcpSocket();

    void recvMsg();
    void sendMsg(PDU *pdu);
    PDU* readPDU();
    PDU* handleMsg(PDU *pdu);
    void clientOffline();

    QString m_strLoginName;
    MsgHandler *m_pmh;
    QByteArray buffer;

};

#endif // MYTCPSOCKET_H
