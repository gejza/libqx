#ifndef QX_DB_DBTABLEMODEL_H
#define QX_DB_DBTABLEMODEL_H

#include "../libqxdb_global.h"
#include <qx/db/idb.h>
#include <qx/model/tablemodel.h>

namespace qx {
namespace db {

class DbEnv;

class LIBQXDB_EXPORT DbTableModel : public Model
{
	Q_OBJECT
    using Super = Model;

public:
    explicit DbTableModel(qx::db::DbEnv *db, int dbnum, QObject *parent = nullptr);

    //Column* addColumn(Column* c);
    //template<class... Args>
    /*Column* addColumn(const QString& title, Column::RoleFnc fnc) {
        return addColumn(Column::make(title, std::move(fnc)));
    }*/
    typename Super::DataType fetchRow(int row) const override;
    // Basic functionality:
    int rowCount(const QModelIndex &parent = QModelIndex()) const override;

    void fetchMore(const QModelIndex &parent) Q_DECL_OVERRIDE;
	virtual bool canFetchMore(const QModelIndex &parent) const Q_DECL_OVERRIDE;
private:
	qx::db::DbEnv* m_db = nullptr;
    int m_dbNum = 0;
    bool m_fetchMore = true;
    QList<KeyValue> m_rows;
};

} // namespace db
} // namespace qx

#endif // QX_DB_DBTABLEMODEL_H
