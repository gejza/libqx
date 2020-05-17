#ifndef QX_CONSOLE_H
#define QX_CONSOLE_H

#include "libqx_global.h"
#include <QObject>

class QSocketNotifier;
class QTextStream;

namespace qx {

class LIBQX_EXPORT Console : public QObject
{
	Q_OBJECT
	using Super = QObject;
public:
	explicit Console(QObject *parent = nullptr);
	~Console() override;

	void grabInput();
	void process();

	void exec(const QString& cmd);

	QTextStream& err();
	QTextStream &out();

	void setWindowTitle(const QString& title);

	Q_SIGNAL void onCmd(char c);
protected:
	void onNotify();
	void showPrompt();
	void hidePrompt();
	void addChar(char c);
	void runCmd();
	void moveHistory(int d);
private:
	QSocketNotifier *m_inputNotifier = nullptr;
	QString m_prompt;
	QString m_cmd;
	bool m_prompted = false;
	QStringList m_history;
	int m_historyPos = 0;
};

} // namespace qx

#endif // QX_CONSOLE_H
