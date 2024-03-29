#include "unixsignalwatcher.h"
#include "src/system/stacktrace.h"
#include "stacktrace.h"
#include <cstdio>
#include <iostream>

#if UNIXWATCHER_ENABLED
#include <QCoreApplication>
#include <QDebug>
#include <QFileInfo>
#include <QSocketNotifier>
#include <sys/socket.h>
#include <unistd.h>

#define UNW_LOCAL_ONLY
#include <dlfcn.h>
#include <execinfo.h>
#include <fcntl.h>
#include <libunwind.h>
#include <link.h>

namespace qx {
namespace system {

static const char *_crash_filename = "./backtrace.dump";

/*void test()
{
    void *buff[200];
    int n = ::backtrace(buff, 199);
    if (n) {
        ::backtrace_symbols_fd(buff, n, STDERR_FILENO);
    }

    unw_context_t context;
    unw_cursor_t cursor;
    unw_getcontext(&context);
    unw_init_local(&cursor, &context);
    unw_word_t pc, sp;
    do {
        unw_get_reg(&cursor, UNW_REG_IP, &pc);
        unw_get_reg(&cursor, UNW_REG_SP, &sp);
        // /lib/libc.so.6(__libc_start_main+0xf3) [0x4a937413]
        //printf("pc=0x%016zx sp=0x%016zx ", (size_t) pc, (size_t) sp);
        ::Dl_info info = {};
        struct link_map *lm = NULL;
        if (::dladdr1((void *) pc, &info, (void **) &lm, RTLD_DL_LINKMAP)) {
            fprintf(stderr,
                    "%s(%s+0x%lx) [%p]\n",
                    info.dli_fname,
                    info.dli_sname ? info.dli_sname : "",
                    pc - (lm->l_addr),
                    (void *) pc);
        }
    } while (unw_step(&cursor) > 0);
    exit(0);
}*/

void _defalut_crash_handler(int signum, siginfo_t *info, void *extra)
{
    ucontext_t *p = (ucontext_t *) extra;
    int val;
    fprintf(stderr, "Signal %d received from parent\n", signum);
    fprintf(stderr, "siginfo address=%p\n", info->si_addr);
    val = p->uc_mcontext.gregs[REG_RIP];
    fprintf(stderr, "address = %x\n================\n", val);

    BackTrace::dumpToFile(_crash_filename);
    std::cerr << "Backtrace dumped to" << _crash_filename << std::endl;
    //::raise(SIGABRT);
    //exit(0);

    /*
    //::signal(signum, SIG_DFL);

    */
    abort();
}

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

void registerDefaultSignalHandler(std::function<void(Backtrace &)> fnc)
{
    //test();
    QFileInfo info1("./backtrace.dump");
    if (!info1.isWritable()) {
        qWarning() << "Crash file" << info1.absoluteFilePath() << "not writable.";
    } else {
        _crash_filename = ::strdup(info1.absoluteFilePath().toLatin1().constData());
    }

    // Register a sigaction which will write to the socket pair
    struct sigaction sigact;
    sigact.sa_sigaction = _defalut_crash_handler;
    sigact.sa_flags = 0;
    ::sigemptyset(&sigact.sa_mask);
    sigact.sa_flags |= SA_SIGINFO;
    if (::sigaction(SIGFPE, &sigact, NULL)) {
        qDebug() << "SIGFPE: sigaction: " << ::strerror(errno);
        return;
    }
    if (::sigaction(SIGSEGV, &sigact, NULL)) {
        qDebug() << "SIGSEGV: sigaction: " << ::strerror(errno);
        return;
    }
    if (::sigaction(SIGILL, &sigact, NULL)) {
        qDebug() << "SIGILL: sigaction: " << ::strerror(errno);
        return;
    }
    if (::sigaction(SIGBUS, &sigact, NULL)) {
        qDebug() << "SIGBUS: sigaction: " << ::strerror(errno);
        return;
    }
}

} // namespace system
} // namespace qx

#endif
