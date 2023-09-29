#ifndef QX_SCRIPTMODULE_H
#define QX_SCRIPTMODULE_H

#include "../libqx_global.h"
#include <QObject>
#include <QLoggingCategory>
#include <QJSValue>

namespace qx {
namespace vm {

class LIBQX_EXPORT ScriptModule : public QObject
{
	Q_OBJECT
    Q_PROPERTY(QString version READ version CONSTANT)
    Q_PROPERTY(QString platform READ platform CONSTANT)
    Q_PROPERTY(QString arch READ arch CONSTANT)

//	Q_PROPERTY(QStringList actions READ actions)
//	Q_PROPERTY(QStringList menus READ menus)
//	Q_PROPERTY(QStringList mapFormats READ mapFormats)
//	Q_PROPERTY(QStringList tilesetFormats READ tilesetFormats)

//	Q_PROPERTY(Tiled::EditableAsset *activeAsset READ activeAsset WRITE setActiveAsset NOTIFY activeAssetChanged)
//	Q_PROPERTY(QList<QObject*> openAssets READ openAssets)

//	Q_PROPERTY(Tiled::MapEditor *mapEditor READ mapEditor)
//	Q_PROPERTY(Tiled::TilesetEditor *tilesetEditor READ tilesetEditor)
	using Super = QObject;
public:
	explicit ScriptModule(QObject *parent = nullptr);

	QString version() const;
	QString platform() const;
	QString arch() const;

	Q_SIGNAL void error(const QString &text);
public slots:
//	void trigger(const QByteArray &actionName) const;
//	void executeCommand(const QString &name, bool inTerminal = false) const;

//	void alert(const QString &text, const QString &title = QString()) const;
//	bool confirm(const QString &text, const QString &title = QString()) const;
//	QString prompt(const QString &label, const QString &text = QString(), const QString &title = QString()) const;

	void log(const QString &text) const;

	void warn(const QString &text, QJSValue activated = QJSValue());
	//void error(const QString &text, QJSValue activated = QJSValue());
};

Q_DECLARE_LOGGING_CATEGORY(logJs)

#define jsInfo() qCInfo(logJs)
#define jsWarning() qCWarning(logJs)
#define jsCritical() qCCritical(logJs)

} // namespace vm
} // namespace qx

#endif // QX_SCRIPTMODULE_H
