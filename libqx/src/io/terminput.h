#ifndef QX_IO_TERMINPUT_H
#define QX_IO_TERMINPUT_H

#include "../libqx_global.h"
#include <QIODevice>

class QSocketNotifier;

namespace qx {
namespace io {

class LIBQX_EXPORT TermInput : public QIODevice
{
	Q_OBJECT
	using Super = QIODevice;
public:
	explicit TermInput(QObject *parent = nullptr);
	~TermInput() Q_DECL_OVERRIDE;
	void grabInput();
	bool open(OpenMode openMode) Q_DECL_OVERRIDE;
	void close() Q_DECL_OVERRIDE;
	//qint64 size() const override;
	//qint64 pos() const override;
	//bool seek(qint64 off) override;
	qint64 bytesAvailable() const Q_DECL_OVERRIDE;
	bool canReadLine() const Q_DECL_OVERRIDE;
	bool isSequential() const Q_DECL_OVERRIDE {return true;}
	qint64 readData(char *data, qint64 maxlen) Q_DECL_OVERRIDE;
	qint64 writeData(const char *data, qint64 len) Q_DECL_OVERRIDE;
	//bool atEnd() const Q_DECL_OVERRIDE;
protected:
	void onNotify();
private:
	QSocketNotifier *m_inputNotifier = nullptr;
	QByteArray m_buff;

};

} // namespace io
} // namespace qx

#endif // QX_IO_TERMINPUT_H
