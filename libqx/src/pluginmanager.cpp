#include "plugin.h"
#include "pluginmanager.h"

#include <QCoreApplication>
#include <QDebug>
#include <QDirIterator>
#include <QJsonArray>
#include <QPluginLoader>
#include <QUiLoader>

namespace qx {

PluginManager::PluginManager(QObject *parent)
	: Super(parent)
{}

PluginManager::~PluginManager()
{
}

PluginManager *PluginManager::instance()
{
    static PluginManager *man = new PluginManager(QCoreApplication::instance());
    return man;
}

void PluginManager::addObject(QObject *object, const QString& fileName)
{
	Q_ASSERT(object);
	// Q_ASSERT(!instance()->mObjects.contains(object));

	Object o(Object::Type::BuildIn);
	o.object = object;
	o.fileName = fileName;
	instance()->m_objects.append(o);
}

QJsonArray PluginManager::pluginsMetadata() const
{
    QJsonArray arr;
    for (const auto& l : instance()->m_objects) {
        if (l.loader) {
            arr.append(l.loader->metaData());
        }
    }
    return arr;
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
		instance()->m_objects.append(Object(Object::Type::PluginStatic, o));
	}

	// Load dynamic plugins
	const auto entryList = dir.entryList(QDir::Files);
	for (const QString &fileName : entryList) {
        auto* loader = new QPluginLoader(dir.absoluteFilePath(fileName), this);
        if (loader->metaData().isEmpty()) {
            qWarning() << "Failed load info from file" << loader->fileName();
            loader->deleteLater();
            continue;
        }
        qInfo() << "PLUGIN" << loader->metaData() << loader->fileName();
        auto& od = m_objects.emplaceBack(Object::Type::Plugin);
        od.loader = loader;
        od.object = loader->instance();
        if (od.object) {
            //qInfo() << "LOADED" << loader.metaData() << loader.fileName();
            if (Plugin *plugin = qobject_cast<Plugin*>(od.object)) {
				plugin->initialize();
			}
		}
	}
}

} // namespace higui
