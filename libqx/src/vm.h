#ifndef QX_VM_H
#define QX_VM_H

#include <QMap>
#include <QStack>
#include <cmath>

namespace qx {

class Runner
{
public:
	QStack<QString> num;
	QStack<char> op;

	void run(char o) {
		int b = num.pop().toInt();
		int a = num.pop().toInt();
		switch (o) {
		case '+':
			num.push(QString::number(a+b) );
			break;
		case '-':
			num.push(QString::number(a-b) );
			break;
		case '*':
			num.push(QString::number(a*b) );
			break;
		case '/':
			num.push(QString::number(a/b) );
			break;
		case '^':
			num.push(QString::number(std::pow(a, b)) );
			break;
		default:
			Q_ASSERT(o == 0);
		}

	}

	void run(const QString& cmd);
};

inline int isop(QChar c)
{
	QMap<QChar, int> oo;
	oo['+'] = 1;
	oo['-'] = 1;
	oo['*'] = 2;
	oo['/'] = 2;
	oo['^'] = 3;
	oo['.'] = 4;
	oo['('] = 5;
	oo[')'] = 5;
	return oo.value(c);
}

class Tokenizer
{
public:
	QString e;
	bool isEmpty() { trim();return e.isEmpty();}
	bool isOp() { trim(); return isop(e.front()) > 0; }
	char getOpt() {char c = e.front().toLatin1();e=e.mid(1).trimmed(); return c;}
	void trim() {e=e.trimmed();}
	QString token() {
		int i = 0;
		while (i < e.size() && e.at(i).isLetterOrNumber()) {
			i++;
		}
		QString ret = e.left(i);
		e = e.mid(i).trimmed();
		return ret;
	}
};

} // namespace qx

#endif // QX_VM_H
