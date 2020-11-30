#include "logprivate.h"

#include <QLoggingCategory>
#include <QSettings>

namespace qx {

namespace {
/*void set_level(QLoggingCategory* cat, QtMsgType enableForLevel)
{
	// NB: note that the numeric values of the Qt*Msg constants are
	//     not in severity order.
	bool debug = (enableForLevel == QtDebugMsg);
	bool info = debug || (enableForLevel == QtInfoMsg);
	bool warning = info || (enableForLevel == QtWarningMsg);
	bool critical = warning || (enableForLevel == QtCriticalMsg);
	cat->setEnabled(QtDebugMsg, debug);
	cat->setEnabled(QtInfoMsg, info);
	cat->setEnabled(QtWarningMsg, warning);
	cat->setEnabled(QtCriticalMsg, critical);
}*/

void set_level(QLoggingCategory *category, MsgType lvl)
{
	category->setEnabled(QtFatalMsg, lvl <= MsgType::Fatal);
	category->setEnabled(QtCriticalMsg, lvl <= MsgType::Critical);
	category->setEnabled(QtWarningMsg, lvl <= MsgType::Warning);
	category->setEnabled(QtInfoMsg, lvl <= MsgType::Info);
	category->setEnabled(QtDebugMsg, lvl <= MsgType::Debug);
}

MsgType level_from_string(const QString& s)
{
	switch (s.at(0).toLower().toLatin1()) {
	case 'd':
		return MsgType::Debug;
	case 'i':
		return MsgType::Info;
	case 'w':
		return MsgType::Warning;
	case 'c':
		return MsgType::Critical;
	case 'f':
		return MsgType::Fatal;
	default:
	case 'p':
		return MsgType::Parent;
	};
}
}
const char *level_to_string(MsgType type)
{
	switch (type) {
	case MsgType::Debug:
		return "debug";
	case MsgType::Info:
		return "info";
	case MsgType::Warning:
		return "warning";
	case MsgType::Critical:
		return "critical";
	case MsgType::Fatal:
		return "fatal";
	case MsgType::Parent:
		return "parent";
	default:
		return "unknown";
	};
}

LogCat::~LogCat()
{
	qDeleteAll(childs.values());
}

void LogCat::dump(int lvl, QTextStream &out)
{
	for (auto it=childs.begin();it != childs.end();++it) {
		for (int i=0;i < lvl;i++) {
			out << " ";
		}
		out << it.key() << "\n";
		it.value()->dump(lvl+1, out);
	}
}

MsgType LogCat::toLevel(const QStringList &path) {
	if (path.isEmpty()) {
		return level;
	}
	if (!childs.contains(path.value(0))) {
		childs.insert(path.value(0), new LogCat());
	}
	MsgType l = childs[path.value(0)]->toLevel(path.mid(1));
	return l != MsgType::Parent ? l : level;
}

void LogCat::setLevel(const QStringList &path, MsgType lvl)
{
	if (path.isEmpty()) {
		level = lvl;
		return;
	}
	if (!childs.contains(path.value(0))) {
		childs.insert(path.value(0), new LogCat());
	}
	childs[path.value(0)]->setLevel(path.mid(1), lvl);
}

void LogCat::save(QSettings &s, const QStringList& pref)
{
	if (!pref.isEmpty()) {
		s.setValue(pref.join('.'), level_to_string(level));
	}
	if (!childs.isEmpty()) {
		for (auto it=childs.begin();it != childs.end();++it) {
			//s.beginGroup(it.key());
			QStringList l = pref;
			l << it.key();
			it.value()->save(s, l);
			//s.endGroup();
		}
	}
}

MsgType LogPrivate::levelFromMsgType(QtMsgType type)
{
	switch (type) {
	case QtDebugMsg:
		return MsgType::Debug;
	case QtInfoMsg:
		return MsgType::Info;
	case QtWarningMsg:
		return MsgType::Warning;
	case QtCriticalMsg:
		return MsgType::Critical;
	case QtFatalMsg:
	default:
		return MsgType::Fatal;
	};
}

LogPrivate::LogPrivate()
{
	cat.level = MsgType::Parent;
	//cat.setLevel(QStringList{"qt"}, MsgType::Warning);
}

LogPrivate::~LogPrivate()
{
}

void LogPrivate::save(QSettings &s)
{
	s.beginGroup("log");
	cat.save(s, QStringList());
	s.endGroup();
}

void LogPrivate::load(QSettings &s)
{
	s.beginGroup("log");
	for (QString k : s.childKeys()) {
		cat.setLevel(k.split('.'),  level_from_string(s.value(k).toString()));
	}
	s.endGroup();

}

void LogPrivate::filter(QLoggingCategory *category)
{
	QStringList cn = QString::fromLatin1(category->categoryName()).split('.');
//	if (cn == QStringList{"default"}) {
//		cn.clear();
//		set_level(category, MsgType::Info);
//		return;
//	}
	MsgType lvl = verbose ? MsgType::Info : cat.toLevel(cn);
	if (lvl != MsgType::Parent) {
		set_level(category, lvl);
	} else if (_old_filter) {
		_old_filter(category);
	}
}

void LogPrivate::install(QLoggingCategory::CategoryFilter f)
{
	auto old = QLoggingCategory::installFilter(f);
	if (old != f) {
		_old_filter = old;
	}
}



} // namespace qx
