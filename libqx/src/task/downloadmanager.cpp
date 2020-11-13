#include "downloadmanager.h"

#include <QCoreApplication>
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QTimer>
#include <QDebug>
#include <QNetworkDiskCache>

namespace qx {
namespace task {
namespace {
QDebug operator<<(QDebug debug, const QNetworkRequest &r)
{
	QDebugStateSaver saver(debug);
	debug.nospace() << r.url() << '(' << r.rawHeaderList().join(',') << ')';
	return debug;
}
}

DownloadManager::DownloadManager(QObject *parent)
	: Super(parent)
{

}

DownloadManager *DownloadManager::instance()
{
	static DownloadManager* m = new DownloadManager(QCoreApplication::instance());
	return m;
}

QNetworkReply *DownloadManager::get(const QUrl &url, qint64 pos)
{
	QNetworkRequest req(url);
	if (pos > 0) {
		QByteArray rangeHeaderValue = "bytes=" + QByteArray::number(pos) + "-";
		req.setRawHeader("Range",rangeHeaderValue);
	}
//	QNetworkRequest req(url);
//	//bytesWritten is incremented in httpReadyRead()
//	reply = qnam.get(req);
	return get(req);
}

QByteArray DownloadManager::getSync(const QUrl &url)
{
	qInfo() << "Fetch" << url;
	QNetworkReply* r = get(url, 0);
	QEventLoop eloop;
	connect(r, &QNetworkReply::finished, &eloop, &QEventLoop::quit);
	QTimer::singleShot(5000, &eloop, &QEventLoop::quit);
	eloop.exec();
	QByteArray ret;
	if (r->isFinished()) {
		ret = r->readAll();
	}
	r->close();
	r->deleteLater();
	return ret;
}

QByteArray DownloadManager::downloadSync(const QUrl &url, bool use_cache)
{
	qInfo() << "Download " << url;
	QNetworkRequest req(url);
	req.setRawHeader("User-Agent", "Mozilla/5.0 (X11; Linux x86_64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/69.0.3497.100 Safari/537.36 OPR/56.0.3051.10");
	if (use_cache) {
		req.setAttribute(QNetworkRequest::CacheLoadControlAttribute, QNetworkRequest::PreferCache);
	}
	QNetworkReply *rep = get(req);
	QEventLoop loop;
	connect(rep, &QNetworkReply::finished, &loop, &QEventLoop::quit);
	loop.exec();
	if (rep->error() != QNetworkReply::NoError) {
		qWarning() << "Network Error" << rep->errorString();
		return QByteArray();
	}
	QVariant fromCache = rep->attribute(QNetworkRequest::SourceIsFromCacheAttribute);
	qInfo() << "page from cache?" << fromCache.toBool();
	rep->deleteLater();
	return rep->readAll();
}

QNetworkReply *DownloadManager::get(const QNetworkRequest &request)
{
	qInfo() << "Request" << request;
	return man()->get(request);
}

QNetworkAccessManager *DownloadManager::man()
{
	if (m_nam) {
		return m_nam;
	}

	m_nam = new QNetworkAccessManager(this);
	//connect(m_nam, &QNetworkAccessManager::finished, this, &DownloadManager::onFinished);

//	QNetworkProxy proxy;
//	proxy.setType(QNetworkProxy::HttpCachingProxy);
//	proxy.setHostName("ignor");
//	proxy.setPort(3128);

//	proxy.setUser("username");
//	proxy.setPassword("password");
//	m_nam->setProxy(proxy);


	QNetworkDiskCache *diskCache = new QNetworkDiskCache(this);
	diskCache->setCacheDirectory(".cacheDir");
	m_nam->setCache(diskCache);
	return m_nam;
}

} // namespace task
} // namespace qx
