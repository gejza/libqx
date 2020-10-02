#ifndef QX_DB_DBTABLEMODEL_H
#define QX_DB_DBTABLEMODEL_H

#include "../libqxdb_global.h"
#include <QAbstractTableModel>

namespace qx {
namespace db {

class DbEnv;

class LIBQXDB_EXPORT DbTableModel : public QAbstractTableModel
{
	Q_OBJECT
	using Super = QAbstractTableModel;
public:
	struct Row
	{
		QByteArray k;
		QByteArray d;
	};
	using FStr = std::function<QVariant(const Row&)>;

	explicit DbTableModel(qx::db::DbEnv* db, int dbnum, QObject *parent = nullptr);

	void addColumn(const QString& name, FStr f);
	// Header:
	QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;

	// Basic functionality:
	int rowCount(const QModelIndex &parent = QModelIndex()) const override;
	int columnCount(const QModelIndex &parent = QModelIndex()) const override;

	QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;

	void fetchMore(const QModelIndex &parent) Q_DECL_OVERRIDE;
	virtual bool canFetchMore(const QModelIndex &parent) const Q_DECL_OVERRIDE;
private:
	qx::db::DbEnv* m_db = nullptr;
	int m_dbNum = 0;
	bool m_fetchMore = true;
	QList<Row> m_rows;

	struct Column
	{
		QString name;
		FStr f;
	};
	QList<Column> m_cols;
};

} // namespace db
} // namespace qx

#endif // QX_DB_DBTABLEMODEL_H
