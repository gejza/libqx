#include "unixsignalwatcher.h"

#if UNIXWATCHER_ENABLED
#include <QCoreApplication>
#include <QSocketNotifier>
#include <QDebug>
#include <sys/socket.h>
#include <unistd.h>

namespace qx {
namespace system {

int UnixSignalWatcher::_sockpair[2] = {0};

UnixSignalWatcher::UnixSignalWatcher(QObject *parent)
	: Super(parent)
{
	// Create socket pair
	if (::socketpair(AF_UNIX, SOCK_STREAM, 0, _sockpair)) {
		qWarning() << "UnixSignalWatcher: socketpair: " << ::strerror(errno);
		return;
	}
	// Create a notifier for the read end of the pair
	_notifier = new QSocketNotifier(_sockpair[1], QSocketNotifier::Read);
	connect(_notifier, &QSocketNotifier::activated, this, &UnixSignalWatcher::onNotify);
	_notifier->setEnabled(true);
}

UnixSignalWatcher *UnixSignalWatcher::instance()
{
	static UnixSignalWatcher* w = new UnixSignalWatcher(QCoreApplication::instance());
	return w;
}

void UnixSignalWatcher::watchForSignal(int signal, Fnc fnc)
{
	_fnc = fnc;
	if (_watchedSignals.contains(signal)) {
		qDebug() << "Already watching for signal" << signal;
		return;
	}

	// Register a sigaction which will write to the socket pair
	struct sigaction sigact;
	sigact.sa_handler = _signalHandler;
	sigact.sa_flags = 0;
	::sigemptyset(&sigact.sa_mask);
	sigact.sa_flags |= 0;//SA_RESTART;
	if (::sigaction(signal, &sigact, NULL)) {
		qDebug() << "UnixSignalWatcher: sigaction: " << ::strerror(errno);
		return;
	}

	_watchedSignals.append(signal);
}

void UnixSignalWatcher::onNotify(int sockfd)
{
	_notifier->setEnabled(false);
	int signal;
	ssize_t nBytes = ::read(sockfd, &signal, sizeof(signal));
	Q_UNUSED(nBytes);
	qInfo() << "Caught signal:" << ::strsignal(signal);
	if (_fnc) {
		_fnc();
	}
	emit unixSignal(signal);
	_notifier->setEnabled(true);
}

void UnixSignalWatcher::_signalHandler(int signal)
{
	ssize_t nBytes = ::write(_sockpair[0], &signal, sizeof(signal));
	Q_UNUSED(nBytes);
}

} // namespace system
} // namespace qx

#endif
