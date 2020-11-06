#ifndef QX_PLUGIN_H
#define QX_PLUGIN_H

#include "libqx_global.h"

#include <QObject>

namespace qx {
namespace ui { class SettingsPanel; }

class LIBQX_EXPORT Plugin : public QObject
{
	Q_OBJECT
	using Super = QObject;
public:
	explicit Plugin(QObject *parent = nullptr);
	virtual void initialize();
	virtual QString localizationFile() const;

	virtual ui::SettingsPanel* settingsPanel(QWidget* parent);
};

} // namespace qx

#endif // QX_PLUGIN_H
