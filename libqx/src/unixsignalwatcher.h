#ifndef QX_UNIXSIGNALWATCHER_H
#define QX_UNIXSIGNALWATCHER_H

#include "libqx_global.h"
#include <QObject>
#include <signal.h>

class QSocketNotifier;

namespace qx {

class LIBQX_EXPORT UnixSignalWatcher : public QObject
{
	Q_OBJECT
	using Super = QObject;

	explicit UnixSignalWatcher(QObject *parent = nullptr);
public:
	static UnixSignalWatcher *instance();

	void watchForSignal(int signal);

	Q_SIGNAL void unixSignal(int signal);
protected:
	void onNotify(int sockfd);
	static void _signalHandler(int signal);
private:
	static int _sockpair[2];
	QSocketNotifier *_notifier = nullptr;
	QList<int> _watchedSignals;
};

} // namespace qx

#endif // QX_UNIXSIGNALWATCHER_H
