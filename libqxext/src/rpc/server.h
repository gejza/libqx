#ifndef QX_RPC_SERVER_H
#define QX_RPC_SERVER_H

#include "../libqxext_global.h"
#include <QObject>

QT_FORWARD_DECLARE_CLASS(QWebSocketServer)
QT_FORWARD_DECLARE_CLASS(QWebSocket)

namespace qx {
namespace rpc {

class LIBQXEXT_EXPORT Server : public QObject
{
	Q_OBJECT
	using Super = QObject;
public:
	explicit Server(quint16 port, QObject *parent = nullptr);
	~Server() override;

	void onNewConnection();
	void processTextMessage(QString message);
	void processBinaryMessage(QByteArray message);
	void socketDisconnected();

	void sendAll(QString message);

private:
	QWebSocketServer *m_pWebSocketServer;
	QList<QWebSocket *> m_clients;
};

} // namespace rpc
} // namespace qx

#endif // QX_RPC_SERVER_H
