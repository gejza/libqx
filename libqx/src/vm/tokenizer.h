#ifndef QX_VM_TOKENIZER_H
#define QX_VM_TOKENIZER_H

#include "../libqx_global.h"

#include <QHash>
#include <QString>

namespace qx {
namespace vm {

class LIBQX_EXPORT Tokenizer
{
public:
	enum class Type {
		End,
		Name,
		String,
		Number,
		Dot,
		Help,
	};
	struct Token
	{

		Type type;
		QStringRef str;
	};

	Tokenizer();
	bool next();
	void setSkipWs(bool skip) {_skip_ws = skip;}
	Type type() const {return _type;}
	QString str() const;
	QString remainStr() const;

	bool is_incomplete = false;
	QString _str;
private:
	int _pos = 0;
	int _end = 0;
	Type _type;
	bool _skip_ws = true;
	QHash<char,Type> _ops;
};


//QString e;
//bool isEmpty() { trim();return e.isEmpty();}
//bool isOp() { trim(); return isop(e.front()) > 0; }
//char getOpt() {char c = e.front().toLatin1();e=e.mid(1).trimmed(); return c;}
//void trim() {e=e.trimmed();}
//QString token() {
//	int i = 0;
//	while (i < e.size() && e.at(i).isLetterOrNumber()) {
//		i++;
//	}
//	QString ret = e.left(i);
//	e = e.mid(i).trimmed();
//	return ret;
//}

} // namespace vm
} // namespace qx

#endif // QX_VM_TOKENIZER_H
