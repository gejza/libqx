#include "logprivate.h"

#include <QLoggingCategory>

namespace qx {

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
	cat.level = MsgType::Debug;
	cat.setLevel(QStringList{"qt"}, MsgType::Warning);
}

LogPrivate::~LogPrivate()
{
}

void LogPrivate::filter(QLoggingCategory *category)
{
	QStringList cn = QString::fromLatin1(category->categoryName()).split('.');
	if (cn == QStringList{"default"}) {
		cn.clear();
	}
	MsgType lvl = cat.toLevel(cn);
	category->setEnabled(QtFatalMsg, lvl <= MsgType::Fatal);
	category->setEnabled(QtCriticalMsg, lvl <= MsgType::Critical);
	category->setEnabled(QtWarningMsg, lvl <= MsgType::Warning);
	category->setEnabled(QtInfoMsg, lvl <= MsgType::Info);
	category->setEnabled(QtDebugMsg, lvl <= MsgType::Debug);
}

} // namespace qx
