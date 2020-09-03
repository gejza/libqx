#include "client.h"

namespace qx {
namespace rpc {

Client::Client(const QUrl &url, QObject *parent) :
	Super(parent),
	m_url(url)
{
		qInfo() << "WebSocket server:" << url;
	connect(&m_webSocket, &QWebSocket::connected, this, &Client::onConnected);
	connect(&m_webSocket, &QWebSocket::disconnected, this, &Client::closed);
	m_webSocket.open(QUrl(url));
}

void Client::sendNext()
{
	m_webSocket.sendTextMessage(QStringLiteral("next"));
}

void Client::onConnected()
{
		qInfo() << "WebSocket connected";
		//emit msg("connected");
	connect(&m_webSocket, &QWebSocket::textMessageReceived,
			this, &Client::onTextMessageReceived);
	//m_webSocket.sendTextMessage(QStringLiteral("Hello, world!"));
}

void Client::onTextMessageReceived(QString message)
{
		qInfo() << "Message received:" << message;
	//m_webSocket.close();
		emit msg(message);
}
} // namespace rpc
} // namespace qx
