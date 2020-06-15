#ifndef QX_RPC_CLIENT_H
#define QX_RPC_CLIENT_H

#include "../libqxext_global.h"
#include <QObject>
#include <QWebSocket>

//QT_FORWARD_DECLARE_CLASS(QWebSocket)

namespace qx {
namespace rpc {

class LIBQXEXT_EXPORT Client : public QObject
{
	Q_OBJECT
	using Super = QObject;
public:
	explicit Client(const QUrl &url, QObject *parent = nullptr);

	void sendNext();
Q_SIGNALS:
	void closed();
	void msg(const QString& message);

private Q_SLOTS:
	void onConnected();
	void onTextMessageReceived(QString message);

private:
	QWebSocket m_webSocket;
	QUrl m_url;
};

} // namespace rpc
} // namespace qx

#endif // QX_RPC_CLIENT_H
