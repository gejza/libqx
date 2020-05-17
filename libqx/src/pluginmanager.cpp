#include "plugin.h"
#include "pluginmanager.h"

#include <QCoreApplication>
#include <QDirIterator>
#include <QPluginLoader>
#include <QDebug>

namespace qx {

PluginManager::PluginManager(QObject *parent)
	: Super(parent)
{

}

PluginManager::~PluginManager()
{
}

PluginManager *PluginManager::instance()
{
	static PluginManager* man = new PluginManager(QCoreApplication::instance());
	return man;
}

void PluginManager::addObject(QObject *object, const QString& fileName)
{
	Q_ASSERT(object);
	//Q_ASSERT(!instance()->mObjects.contains(object));

	Object o{Object::Type::BuildIn,object,fileName};
	instance()->m_objects.append(o);
}

void PluginManager::loadPlugins(const QString& pluginsdir)
{
	for (auto* o : qx::PluginManager::objects<qx::Plugin>()) {
		o->initialize();
	}
	QDir dir;
	if (QDir::isAbsolutePath(pluginsdir)) {
		dir.setPath(pluginsdir);
	}
	else {
		dir.setPath(QCoreApplication::applicationDirPath());
#if defined(Q_OS_WIN)
		if (dir.dirName().toLower() == "debug" || dir.dirName().toLower() == "release") {
			dir.cdUp();
		}
#elif defined(Q_OS_MAC)
		if (dir.dirName() == "MacOS") {
			dir.cdUp();
			dir.cdUp();
			dir.cdUp();
		}
#endif
		dir.cd(pluginsdir);
	}

	qInfo() << "Load plugins from" << dir;
	// Load static plugins
	const QObjectList &staticPluginInstances = QPluginLoader::staticInstances();
	for (QObject *o : staticPluginInstances) {
		if (Plugin *plugin = qobject_cast<Plugin*>(o)) {
			plugin->initialize();
		}
		instance()->m_objects.append(Object{Object::Type::PluginStatic,o,QString()});
	}

	// Load dynamic plugins
	const auto entryList = dir.entryList(QDir::Files);
	for (const QString &fileName : entryList) {
		QPluginLoader loader(dir.absoluteFilePath(fileName));
		QObject *po = loader.instance();
		if (po) {
			qInfo() << "PLUGIN" << loader.metaData() << loader.fileName();
			if (Plugin *plugin = qobject_cast<Plugin*>(po)) {
				plugin->initialize();
			}
			instance()->m_objects.append(Object{Object::Type::Plugin,po,loader.fileName()});
		}
	}
}

} // namespace higui
