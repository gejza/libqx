#ifndef QX_DB_IDB_H
#define QX_DB_IDB_H

#include "../libqx_global.h"
#include "../model/tablemodel.h"

namespace qx {
namespace db {

struct LIBQX_EXPORT KeyValue
{
    QByteArray k;
    QByteArray d;

    operator bool() const { return !k.isEmpty(); }
};

class LIBQX_EXPORT ICursor
{
public:
    //explicit DbCursor();
    //DbCursor(DbCursor&&) = default;
    //DbCursor(DbCursorPrivate* priv);

    //DbCursor& operator=(DbCursor&& o);
    virtual ~ICursor();

    virtual bool next() = 0;
    virtual QByteArray key() const = 0;
    virtual QByteArray value() const = 0;
    virtual void close() = 0;
};

using Model = model::TableModel<KeyValue>;


} // namespace db
} // namespace qx

#endif // QX_DB_IDB_H
