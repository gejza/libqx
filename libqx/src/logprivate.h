#ifndef QX_LOGPRIVATE_H
#define QX_LOGPRIVATE_H

#include <QHash>
#include <QLoggingCategory>
#include <QVector>

class QTextStream;

namespace qx {

class LogOutput;

enum class MsgType {
	Debug = 0,
	Info = 1,
	Warning = 2,
	Critical = 3,
	Fatal = 4,
	Parent = 100,
};

const char* levelToString(MsgType type);

struct LogCat
{
public:
	MsgType level = MsgType::Parent;
	QHash<QString, LogCat*> childs;
	~LogCat();
	void dump(int lvl, QTextStream& out);

	MsgType toLevel(const QStringList& path);
	void setLevel(const QStringList& path, MsgType lvl);
};

class LogPrivate
{
public:
	static MsgType levelFromMsgType(QtMsgType type);
	LogPrivate();
	~LogPrivate();
	void filter(QLoggingCategory *category);
	void install(QLoggingCategory::CategoryFilter f);
	LogCat cat;
	QVector<LogOutput*> outs;
	bool enable_stdout = true;
	QLoggingCategory::CategoryFilter _old_filter = nullptr;
};

} // namespace qx

#endif // QX_LOGPRIVATE_H
