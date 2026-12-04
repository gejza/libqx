#include "pluginmanager.h"
#include "plugin.h"

#include "assert.h"
#include "qjsonarray.h"

#include <QCoreApplication>
#include <QDebug>
#include <QDirIterator>
#include <QJsonArray>
#include <QPluginLoader>
#include <QUiLoader>

namespace qx {

QX_CATEGORY("qx.plugins");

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
    QX_ASSERT2(object);
    // Q_ASSERT(!instance()->mObjects.contains(object));
    QX_NOT_IMPLEMENTED("Not implemented");
    /*Object o(Object::Type::BuildIn);
	o.object = object;
	o.fileName = fileName;
	instance()->m_objects.append(o);*/
}

QJsonArray PluginManager::pluginsMetadata() const
{
    QJsonArray arr;
    for (const auto &l : instance()->m_plugins) {
        arr.append(l->metaData());
    }
    return arr;
}

void PluginManager::loadPlugins(const QString& pluginsdir)
{
    /*for (auto* o : qx::PluginManager::objects<qx::Plugin>()) {
		o->initialize();
	}*/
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
    //QPluginLoader::staticPlugins();
    // Load static plugins
    const QObjectList &staticPluginInstances = QPluginLoader::staticInstances();
    for (QObject *o : staticPluginInstances) {
        if (Plugin *plugin = qobject_cast<Plugin *>(o)) {
            plugin->initialize();
        }
        QX_NOT_IMPLEMENTED("Static plugins not implemented");
        //instance()->m_objects.append(Object(Type::PluginStatic, o));
    }

    // Load dynamic plugins
    const auto entryList = dir.entryList(QDir::Files);
    for (const QString &fileName : entryList) {
        std::unique_ptr<PluginInfo> pi(new PluginInfo(Type::Plugin, nullptr));
        pi->fileName = fileName;
        pi->loader.setFileName(dir.absoluteFilePath(fileName));
        if (pi->metaData().isEmpty()) {
            qWarning() << "Failed load info from file" << pi->loader.fileName()
                       << pi->loader.errorString();
            continue;
        }
        qInfo() << *pi;

        //od.object = loader->instance();
        /*if (od.object) {
            //qInfo() << "LOADED" << loader.metaData() << loader.fileName();
            if (Plugin *plugin = qobject_cast<Plugin*>(od.object)) {
				plugin->initialize();
			}
		}*/
        m_plugins.append(pi.release());
    }
}

QStringList toStringList(const QJsonArray &keys)
{
    QStringList ret;
    for (const auto &v : keys) {
        ret << v.toString();
    }
    return ret;
}

QList<PluginManager::PluginInfo *> PluginManager::getByKey(const QString &key)
{
    QList<PluginManager::PluginInfo *> ret;
    for (auto *pi : m_plugins) {
        if (toStringList(pi->metaData().value("MetaData").toObject().value("Keys").toArray())
                .contains(key)) {
            ret << pi;
        }
    }
    return ret;
}

QObject *PluginManager::PluginInfo::obj()
{
    if (!object) {
        if (loader.instance()) {
            if (!initialized) {
                if (Plugin *plugin = qobject_cast<Plugin *>(loader.instance())) {
                    plugin->initialize();
                }
            }
            return loader.instance();
        } else {
            QX_ERROR(loader.errorString());
        }
    }
    return object;
}

QObject *PluginManager::PluginInfo::obj() const
{
    return object;
}

QString PluginManager::PluginInfo::name() const
{
    return metaData().value("MetaData").toObject().value("Name").toString();
}

} // namespace qx

QDebug operator<<(QDebug dbg, const qx::PluginManager::PluginInfo &pi)
{
    dbg << "PLUGIN" << pi.metaData() << pi.loader.fileName();
    return dbg;
}
