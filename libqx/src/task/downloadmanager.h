#ifndef QX_TASK_DOWNLOADMANAGER_H
#define QX_TASK_DOWNLOADMANAGER_H

#include "../libqx_global.h"
#include <QObject>
class QNetworkReply;
class QNetworkAccessManager;
class QNetworkRequest;

namespace qx {
namespace task {

class LIBQX_EXPORT DownloadManager : public QObject
{
	Q_OBJECT
	using Super = QObject;
public:
	explicit DownloadManager(QObject *parent = nullptr);
	static DownloadManager *instance();

	//DownJob* getQueued(const QUrl& url, int priority);

	QNetworkReply *get(const QUrl& url, qint64 pos);
	QByteArray getSync(const QUrl& url);

	QByteArray downloadSync(const QUrl& url, bool use_cache);

	//void planNext();

	//int DOWN_MAX = 4;
protected:
	//void onFinished(QNetworkReply *reply);
	QNetworkAccessManager* man();
	QNetworkReply *get(const QNetworkRequest &request);
private:
	QNetworkAccessManager* m_nam = nullptr;
	//QMap<QNetworkReply*,DownJob*> m_currDown;
	//QList<DownJob*> m_queue;
};

} // namespace task
} // namespace qx

#endif // QX_TASK_DOWNLOADMANAGER_H
