#ifndef QX_DB_DBTABLEMODEL_H
#define QX_DB_DBTABLEMODEL_H

#include "../libqxdb_global.h"
#include <qx/model/abstractmodel.h>

namespace qx {
namespace db {

class DbEnv;

struct Row
{
    QByteArray k;
    QByteArray d;

    operator bool() const {
        return !k.isEmpty();
    }
};

class LIBQXDB_EXPORT DbTableModel : public model::TableModel<Row>
{
	Q_OBJECT
    using Super = model::TableModel<Row>;
public:

	explicit DbTableModel(qx::db::DbEnv* db, int dbnum, QObject *parent = nullptr);

    //Column* addColumn(Column* c);
    //template<class... Args>
    /*Column* addColumn(const QString& title, Column::RoleFnc fnc) {
        return addColumn(Column::make(title, std::move(fnc)));
    }*/
    Super::DataType fetchRow(int row) const override;
	// Basic functionality:
	int rowCount(const QModelIndex &parent = QModelIndex()) const override;

	void fetchMore(const QModelIndex &parent) Q_DECL_OVERRIDE;
	virtual bool canFetchMore(const QModelIndex &parent) const Q_DECL_OVERRIDE;
private:
	qx::db::DbEnv* m_db = nullptr;
	int m_dbNum = 0;
	bool m_fetchMore = true;
	QList<Row> m_rows;
};

} // namespace db
} // namespace qx

#endif // QX_DB_DBTABLEMODEL_H
