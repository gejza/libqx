#include "dbtablemodel.h"
#include "dbenv.h"

#include <qx/utils.h>

namespace qx {
namespace db {

DbTableModel::DbTableModel(qx::db::DbEnv *db, int dbnum, QObject *parent)
	: Super(parent), m_db(db), m_dbNum(dbnum)
{
    qDeleteAll(m_cols);
}

DbTableModel::DataType DbTableModel::fetchRow(int row) const
{
    return m_rows.at(row);
}

int DbTableModel::rowCount(const QModelIndex &parent) const
{
	if (parent.isValid())
		return 0;

	return m_rows.count();
}

void DbTableModel::fetchMore(const QModelIndex &parent)
{
	if (parent.isValid() || !m_fetchMore) {
		return;
	}
	beginResetModel();
	qx::db::DbCursor crx = m_db->cursor(m_dbNum);
    while (crx.next()) {
        KeyValue r;
        r.k = QByteArray::fromStdString(crx.key().toStdString());
		r.d = QByteArray::fromStdString(crx.value().toStdString());
		m_rows.append(r);
    }
    crx.close();
    m_fetchMore = false;
	endResetModel();
}

bool DbTableModel::canFetchMore(const QModelIndex &parent) const
{
	if (!parent.isValid()) {
		return m_fetchMore;
	}
	return false;
}

} // namespace db
} // namespace qx
