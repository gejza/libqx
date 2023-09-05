#include "dbtablemodel.h"
#include "dbenv.h"

#include <qx/utils.h>

namespace qx {
namespace db {

DbTableModel::DbTableModel(qx::db::DbEnv *db, int dbnum, QObject *parent)
	: Super(parent), m_db(db), m_dbNum(dbnum)
{
}

void DbTableModel::addColumn(const QString &name, DbTableModel::FStr f)
{
	beginInsertColumns(QModelIndex(), m_cols.count(), m_cols.count());
	Column c;
	c.name = name;
	c.f = f;
	m_cols.append(c);
	endInsertColumns();
}

QVariant DbTableModel::headerData(int section, Qt::Orientation orientation, int role) const
{
	if (orientation != Qt::Horizontal || role != Qt::DisplayRole) {
		return QVariant();
	}
	if (section < m_cols.count()) {
		return m_cols.at(section).name;
	}

	return QVariant();
}

int DbTableModel::rowCount(const QModelIndex &parent) const
{
	if (parent.isValid())
		return 0;

	return m_rows.count();
}

int DbTableModel::columnCount(const QModelIndex &parent) const
{
	if (parent.isValid())
		return 0;

	return m_cols.count();
}

QVariant DbTableModel::data(const QModelIndex &index, int role) const
{
	if (!index.isValid())
		return QVariant();

	if (role == Qt::DisplayRole) {
		return data(index, Qt::EditRole);
    }
    if (role == Qt::ToolTipRole) {
        return data(index, Qt::EditRole);
    }
	if (role == Qt::EditRole) {
		return m_cols.at(index.column()).f(m_rows.at(index.row()));
	}

	return QVariant();
}

void DbTableModel::fetchMore(const QModelIndex &parent)
{
	if (parent.isValid() || !m_fetchMore) {
		return;
	}
	beginResetModel();
	qx::db::DbCursor crx = m_db->cursor(m_dbNum);
	while (crx.next()) {
		Row r;
		r.k = QByteArray::fromStdString(crx.key().toStdString());
		r.d = QByteArray::fromStdString(crx.value().toStdString());
		m_rows.append(r);
	}
	crx.free();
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
