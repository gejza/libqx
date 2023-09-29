#ifndef QX_UNIXSIGNALWATCHER_H
#define QX_UNIXSIGNALWATCHER_H

#ifndef UNIXWATCHER_ENABLED
#warning "Unix signal watcher not specified"
#endif
#if UNIXWATCHER_ENABLED

#include "../libqx_global.h"
#include <QObject>

#include <signal.h>

class QSocketNotifier;

namespace qx {
namespace system {

class LIBQX_EXPORT UnixSignalWatcher : public QObject
{
	Q_OBJECT
	using Super = QObject;

	explicit UnixSignalWatcher(QObject *parent = nullptr);
public:
	using Fnc = std::function<void(void)>;
	static UnixSignalWatcher *instance();

	void watchForSignal(int signal, Fnc fnc = nullptr);

	Q_SIGNAL void unixSignal(int signal);
protected:
	void onNotify(int sockfd);
	static void _signalHandler(int signal);
private:
	static int _sockpair[2];
	QSocketNotifier *_notifier = nullptr;
	QList<int> _watchedSignals;
	Fnc _fnc;
};

} // namespace system
} // namespace qx

#endif

#endif // QX_UNIXSIGNALWATCHER_H
