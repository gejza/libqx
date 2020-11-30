#ifndef QX_LOGPRIVATE_H
#define QX_LOGPRIVATE_H

#include <QHash>
#include <QLoggingCategory>
#include <QVector>

class QTextStream;
class QSettings;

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

const char* level_to_string(MsgType type);

struct LogCat
{
public:
	MsgType level = MsgType::Parent;
	QHash<QString, LogCat*> childs;
	~LogCat();
	void dump(int lvl, QTextStream& out);

	MsgType toLevel(const QStringList& path);
	void setLevel(const QStringList& path, MsgType lvl);

	void save(QSettings& s, const QStringList &pref);
};

class LogPrivate
{
public:
	static MsgType levelFromMsgType(QtMsgType type);
	LogPrivate();
	~LogPrivate();
	void save(QSettings& s);
	void load(QSettings& s);
	void filter(QLoggingCategory *category);
	void install(QLoggingCategory::CategoryFilter f);
	LogCat cat;
	QVector<LogOutput*> outs;
	bool enable_stdout = true;
	int verbose = 0;
	QLoggingCategory::CategoryFilter _old_filter = nullptr;
};

} // namespace qx

#endif // QX_LOGPRIVATE_H
