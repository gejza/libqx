#include "server.h"

#include <QWebSocket>
#include <QWebSocketServer>

namespace qx {
namespace rpc {

Server::Server(quint16 port, QObject *parent) :
	Super(parent),
	m_pWebSocketServer(new QWebSocketServer(QStringLiteral("Echo Server"),
											QWebSocketServer::NonSecureMode, this))
{
	if (m_pWebSocketServer->listen(QHostAddress::Any, port)) {
		qInfo() << "Echoserver listening on port" << port;
		connect(m_pWebSocketServer, &QWebSocketServer::newConnection,
				this, &Server::onNewConnection);
		//connect(m_pWebSocketServer, &QWebSocketServer::closed, this, &Server::closed);
	}
}

Server::~Server()
{
	m_pWebSocketServer->close();
	qDeleteAll(m_clients.begin(), m_clients.end());
}

void Server::onNewConnection()
{
	QWebSocket *pSocket = m_pWebSocketServer->nextPendingConnection();

	connect(pSocket, &QWebSocket::textMessageReceived, this, &Server::processTextMessage);
	connect(pSocket, &QWebSocket::binaryMessageReceived, this, &Server::processBinaryMessage);
	connect(pSocket, &QWebSocket::disconnected, this, &Server::socketDisconnected);

	m_clients << pSocket;
}

void Server::processTextMessage(QString message)
{
	QWebSocket *pClient = qobject_cast<QWebSocket *>(sender());
	qInfo() << "Message received:" << message;
	if (pClient) {
		pClient->sendTextMessage(message);
	}
}

void Server::processBinaryMessage(QByteArray message)
{
	QWebSocket *pClient = qobject_cast<QWebSocket *>(sender());
	qInfo() << "Binary Message received:" << message;
	if (pClient) {
		pClient->sendBinaryMessage(message);
	}
}

void Server::socketDisconnected()
{
	QWebSocket *pClient = qobject_cast<QWebSocket *>(sender());
	qInfo() << "socketDisconnected:" << pClient;
	if (pClient) {
		m_clients.removeAll(pClient);
		pClient->deleteLater();
	}
}

void Server::sendAll(QString message)
{
	for (auto it=m_clients.begin(); it != m_clients.end();++it) {
		(*it)->sendTextMessage(message);
	}
}

} // namespace rpc
} // namespace qx
