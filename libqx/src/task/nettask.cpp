#include "nettask.h"
#include "downloadmanager.h"

#include <QFileInfo>
#include <QDebug>
#include <QNetworkReply>

namespace qx {
namespace task {

NetTask::NetTask(qx::task::TaskControl *tc, QObject *parent)
	: Super(parent), m_tc(tc)
{

}

QUrl NetTask::url() const
{
	return m_url;
}

QString NetTask::urlString() const
{
	return url().toString();
}

void NetTask::setUrl(const QUrl &url)
{
	m_url = url;
}

QString NetTask::fileName() const
{
	return m_file.fileName();
}

void NetTask::setFileName(const QString &fileName)
{
	m_file.setFileName(fileName);
	m_baseBytes = QFileInfo(fileName).size();
}

void NetTask::start()
{
	if (m_status != Stopped && m_status != Failed) {
		return;
	}
	setStatus(Probing);
	if (!m_file.isOpen()) {
		if (!m_file.open(QFile::WriteOnly | QIODevice::Append)) {
			qWarning() << "Failed open" << m_file.fileName() << "for write.";
			setStatus(Failed);
			return;
		}
	}
	m_baseBytes = m_file.pos();
	qInfo() << "Append file" << m_file.fileName() << "from pos" << m_baseBytes;

	if (!m_reply) {
		m_reply = DownloadManager::instance()->get(m_url, m_file.pos());
		connect(m_reply, &QNetworkReply::readyRead, this, &NetTask::onReadyRead);
		connect(m_reply, &QNetworkReply::finished, this, &NetTask::onFinished);
		connect(m_reply, &QNetworkReply::downloadProgress, this, &NetTask::onProgress);
		//m_time.restart();
		setStatus(Downloading);
	}
}

void NetTask::stop()
{
	if (m_reply) {
		disconnect(m_reply, &QNetworkReply::finished, this, &NetTask::onFinished);
		m_reply->abort();
		m_reply->deleteLater();
		m_reply = nullptr;
		setStatus(Stopped);
	}
}

void NetTask::setStatus(State s)
{
	m_status = s;
	emit statusChanged(s);
}

void NetTask::onFinished()
{
	if (m_reply) {
		m_reply->deleteLater();
		m_reply = nullptr;
	}
	if (m_file.isOpen()) {
		m_file.close();
	}
	setStatus(Succeeded);
	emit finished();
	//TheApp::instance()->trayIcon()->showMessage(tr("Download finish"), m_file.fileName());
}

void NetTask::onReadyRead()
{
	if (!m_reply) {
		return;
	}
	if (!m_file.isOpen()) {
		qWarning() << "Not open" << m_file.fileName() << "for write.";
		setStatus(Failed);
		return;
	}
	m_file.write(m_reply->readAll());
}

void NetTask::onProgress(qint64 bytesReceived, qint64 bytesTotal)
{
	m_downBytes = bytesReceived;
	m_totBytes = bytesTotal;
}

} // namespace task
} // namespace qx
