#ifndef QX_IO_IOSTREAM_H
#define QX_IO_IOSTREAM_H

#include "../libqx_global.h"

#include <QIODevice>
#include <QTextStream>

namespace qx {
namespace io {

class LIBQX_EXPORT IOStream : public QIODevice
{
	Q_OBJECT
	using Super = QIODevice;
public:
	explicit IOStream(QObject *parent = nullptr);

	bool open(OpenMode openMode) override;
	//void close() override;
	//qint64 size() const override;
	//qint64 pos() const override;
	//bool seek(qint64 off) override;
	bool isSequential() const override {return true;}
	//bool canReadLine() const override;

	void printEscaped(const char *c, size_t n);
	//virtual void setColor(Qt::GlobalColor c) = 0;
	//virtual void resetColor() = 0;

protected:
	//#ifndef QT_NO_QOBJECT
	//    void connectNotify(const QMetaMethod &) override;
	//    void disconnectNotify(const QMetaMethod &) override;
	//#endif

	qint64 readData(char *data, qint64 maxlen) override;
	//qint64 writeData(const char *data, qint64 len) override;
};

class LIBQX_EXPORT TermOut : public QTextStream
{
	using Super = QTextStream;
public:
	explicit TermOut(QIODevice* dev);
	~TermOut() override;
	TermOut& esc(char c, int n = -1);

};

TermOut& operator<<(TermOut& out, Qt::GlobalColor c);

} // namespace io
} // namespace qx

#endif // QX_IO_IOSTREAM_H
