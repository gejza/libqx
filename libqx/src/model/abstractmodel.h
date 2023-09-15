#ifndef QX_MODEL_ABSTRACTMODEL_H
#define QX_MODEL_ABSTRACTMODEL_H

#include "modelcolumn.h"
#include <QAbstractItemModel>
#include <QVariant>
#include <functional>


QT_FORWARD_DECLARE_CLASS(QAction)

namespace qx {
namespace model {

// base class
class LIBQX_EXPORT IModelPaintDelegate
{
public:
    virtual ~IModelPaintDelegate();
    virtual bool paint(QPainter* painter, const QStyleOptionViewItem &option, const QVariant& data) const = 0;
    virtual QSize sizeHint(const QStyleOptionViewItem &option) const = 0;
};

class LIBQX_EXPORT IModelEditorDelegate
{
public:
    virtual ~IModelEditorDelegate();
    virtual QWidget *createEditor(QWidget *parent, const QStyleOptionViewItem &option,
                                  const QModelIndex &index) const = 0;
    virtual bool setEditorData(QWidget *editor, const QModelIndex &index) const;
    virtual bool setModelData(QWidget *editor, QAbstractItemModel *model,
                              const QModelIndex &index) const;
};

template<typename EDITOR>
class EditorDelegate : public qx::model::IModelEditorDelegate
{
public:
    QWidget *createEditor(QWidget *parent, const QStyleOptionViewItem &option,
                          const QModelIndex &index) const override {
        return new EDITOR(parent);
    }
};

class LIBQX_EXPORT AbstractModel : public QAbstractItemModel
{
	Q_OBJECT

	using Super = QAbstractItemModel;
public:
    enum {
        ColumnRole = Qt::UserRole + 10,
        PaintDelegateRole,
        EditorDelegateRole,
    };
	explicit AbstractModel(QObject *parent = nullptr);
};

class LIBQX_EXPORT AbstractTableModel : public AbstractModel
{
	Q_OBJECT

	using Super = AbstractModel;
public:
	explicit AbstractTableModel(QObject *parent = nullptr);

	QModelIndex index(int row, int column, const QModelIndex &parent = QModelIndex()) const override;
	QModelIndex sibling(int row, int column, const QModelIndex &) const override;
	Qt::ItemFlags flags(const QModelIndex &index) const override;
    QHash<int, QByteArray> roleNames() const override;
	using QObject::parent;
    virtual QList<QAction*> getContextActions(const QModelIndex &index) const {return QList<QAction*>();}

    virtual IModelColumn* getColumn(int col) const = 0;

    // Header:
    QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override final;

private:
    Q_DISABLE_COPY(AbstractTableModel)
	QModelIndex parent(const QModelIndex &) const override;
	bool hasChildren(const QModelIndex &parent) const override;
};

} // namespace model
} // namespace qx

#endif // QX_MODEL_ABSTRACTMODEL_H
