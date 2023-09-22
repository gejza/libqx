#include "nettask.h"
#include "downloadmanager.h"
#include "taskinterface.h"
#include "../utils.h"

#include <qx/string/format.h>

#include <QFileInfo>
#include <QDebug>
#include <QNetworkReply>

namespace qx {
namespace task {

NetTask::NetTask(TaskInterface *tc, QObject *parent)
	: Super(parent), m_tc(tc)
{
	if (m_tc) {
		m_tc->addref();
	}
}

NetTask::~NetTask()
{
	if (m_tc) {
		m_tc->deref();
	}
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
    qInfo() << "Append file" << m_file.fileName() << "from pos" << qx::string::fileSizeToString(m_baseBytes)	;
	if (m_tc) {
		m_tc->setAlready(m_baseBytes);
	}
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
	if (m_tc) {
		m_tc->setFinished(tr("Finished download %1").arg(m_file.fileName()));
	}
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
	QByteArray d = m_reply->readAll();
	m_file.write(d);
	if (m_tc) {
		m_tc->reportProgressBytes(d.size());
	}
}

void NetTask::onProgress(qint64 bytesReceived, qint64 bytesTotal)
{
	if (m_tc) {
		m_tc->setProgress(bytesReceived, bytesTotal);
	}
}

} // namespace task
} // namespace qx
