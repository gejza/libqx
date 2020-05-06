#ifndef QX_PLUGIN_H
#define QX_PLUGIN_H

#include "libqx_global.h"

#include <QObject>

namespace qx {

class LIBQX_EXPORT Plugin : public QObject
{
	Q_OBJECT
	using Super = QObject;
public:
	explicit Plugin(QObject *parent = nullptr);
	virtual void initialize();
	virtual QString localizationFile() const;
};

} // namespace higui

#endif // QX_PLUGIN_H
