#ifndef CLIENT_H
#define CLIENT_H

#include "protocol.h"
#include "reshandler.h"

#include <QTcpSocket>
#include <QWidget>

QT_BEGIN_NAMESPACE
namespace Ui { class Client; }
QT_END_NAMESPACE

class Client : public QWidget
{
    Q_OBJECT

public:

    ~Client();
    void loadConfig();
    static Client& getInstance();
    void recvMsg();
    void sendMsg(PDU* pdu);
    PDU* readPDU();
    void handleMsg();
    Reshandler* m_prh;
    QString m_strRootPath;
    QString m_strLoginName;
    QByteArray buffer;
    QTcpSocket getSocket();
    QTcpSocket m_socket;

    void handleMsg(PDU *pdu);
public slots:
    void showConnected();


private slots:

//    void on_send_LB_clicked();

    void on_regist_PB_clicked();

    void on_login_PB_clicked();

private:
    Ui::Client *ui;
    QString m_strIP;
    quint16 m_usPort;


    Client(QWidget *parent = nullptr);
    Client(const Client& instance) = delete;
    Client& operator = (const Client) = delete;

};


#endif // CLIENT_H
