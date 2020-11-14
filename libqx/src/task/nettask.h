#ifndef QX_TASK_NETTASK_H
#define QX_TASK_NETTASK_H

#include "../libqx_global.h"
#include "taskinterface.h"
#include <QFile>
#include <QObject>
#include <QUrl>

class QNetworkReply;

namespace qx {
namespace task {

class TaskControl;

class LIBQX_EXPORT NetTask : public QObject
{
	Q_OBJECT

	using Super = QObject;
public:
	enum State {
		/// Download is stopped
		Stopped,
		/// Download metadata is being retrieved
		Probing,
		/// Space is being allocated on disk
		Allocating,
		/// File is being downloaded
		Downloading,
		/// An error has occurred
		Failed,
		/// The download completed
		Succeeded
	};
	Q_ENUM(State)

	explicit NetTask(TaskInterface* tc, QObject *parent = nullptr);
	~NetTask() Q_DECL_OVERRIDE;

	QUrl url() const;
	QString urlString() const;
	void setUrl(const QUrl &url);

	QString fileName() const;
	void setFileName(const QString &fileName);

	qreal percent() const;

	QString statusString() const;
	QString desc() const;
	State status() const {return m_status;}

	void start();
	void stop();

	Q_SIGNAL void statusChanged(State s);
	Q_SIGNAL void finished();
protected:
	void setStatus(State s);
	void onFinished();
	void onReadyRead();
	void onProgress(qint64 bytesReceived, qint64 bytesTotal);
protected:
	TaskInterface* m_tc = nullptr;
	State m_status = Stopped;
	QNetworkReply * m_reply = nullptr;
	QUrl m_url;
	//QString m_fileName;
	QFile m_file;
	qint64 m_baseBytes = 0; // already down bytes
	//qint64 m_downBytes = 0;
	//qint64 m_totBytes = 0;
	qint64 mSize = -1;

};

} // namespace task
} // namespace qx

#endif // QX_TASK_NETTASK_H
