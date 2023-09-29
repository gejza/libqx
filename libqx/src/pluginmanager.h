#ifndef QX_PLUGINMANAGER_H
#define QX_PLUGINMANAGER_H

#include "libqx_global.h"

#include <QMap>
#include <QObject>
#include <QPluginLoader>

class QDir;
class QWidget;

namespace qx {

class LIBQX_EXPORT PluginManager : public QObject
{
    Q_OBJECT

    using Super = QObject;

public:
    struct Object
    {
        enum class Type {
            BuildIn,
            PluginStatic,
            Plugin,
        } type;
        Object(Type t, QObject *o = nullptr)
            : type(t)
            , object(o)
        {}
        bool enableLoad = true;
        QObject *object = nullptr;
        QString fileName;
        QPluginLoader *loader = nullptr;
    };

    /**
	 * Returns the plugin manager instance.
	 */
    static PluginManager *instance();

    /**
	 * Scans the plugin directory for plugins and attempts to load them.
	 */
    void loadPlugins(const QString &dir);

    /**
	 * Returns the list of plugins found by the plugin manager.
	 */
    //const QList<PluginFile> &plugins() const { return mPlugins; }

    /**
	 * Adds the given \a object. This allows the object to be found later based
	 * on the interfaces it implements.
	 */
    static void addObject(QObject *object, const QString &fileName);

    /**
	 * Removes the given \a object.
	 */
    //static void removeObject(QObject *object);

    /**
	 * Returns the list of objects that implement a given interface.
	 */
    template<typename T>
    static QList<T *> objects()
    {
        QList<T *> ret;
        for (auto it = instance()->m_objects.rbegin(); it != instance()->m_objects.rend(); ++it) {
            if (T *o = qobject_cast<T *>(it->object)) {
                ret.append(o);
            }
        }
        return ret;
    }

    /**
	 * Calls the given function for each object implementing a given interface.
	 */
    template<typename T>
    static void each(std::function<void(T *)> function)
    {
        for (auto it = instance()->m_objects.rbegin(); it != instance()->m_objects.rend(); ++it) {
            if (T *o = qobject_cast<T *>(it->object)) {
                function(o);
            }
        }
    }

    /**
	 * Calls the given function for each object implementing a given interface,
	 * returning the first one for which `true` is returned.
	 */
    template<typename T>
    static T *find(std::function<bool(T *)> function)
    {
        for (auto it = instance()->m_objects.rbegin(); it != instance()->m_objects.rend(); ++it) {
            if (T *o = qobject_cast<T *>(it->object)) {
                if (function(o)) {
                    return o;
                }
            }
        }
        return nullptr;
    }

    static auto begin() { return instance()->m_objects.constBegin(); }
    static auto end() { return instance()->m_objects.constEnd(); }

    QJsonArray pluginsMetadata() const;

private:
    //class Data;
    //static Data *_d = nullptr;
    //QExplicitlySharedDataPointer<Data> _d;
    Q_DISABLE_COPY(PluginManager)

    PluginManager(QObject *parent = nullptr);
    ~PluginManager();

    QList<Object> m_objects;
};

} // namespace qx

#endif // QX_PLUGINMANAGER_H
