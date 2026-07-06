#include "sortfilterproxymodel.h"
#include "vehiclemodel.h"

SortFilterProxyModel::SortFilterProxyModel(QObject *parent)
    : QSortFilterProxyModel(parent)
{
    setFilterCaseSensitivity(Qt::CaseInsensitive);
    setFilterKeyColumn(-1);
}

void SortFilterProxyModel::setFilterString(const QString &pattern)
{
    m_filterPattern = pattern;
    invalidateFilter();
}

bool SortFilterProxyModel::filterAcceptsRow(int sourceRow, const QModelIndex &sourceParent) const
{
    if (m_filterPattern.isEmpty())
        return true;

    QModelIndex index = sourceModel()->index(sourceRow, 0, sourceParent);
    VehicleModel *model = qobject_cast<VehicleModel*>(sourceModel());
    if (!model)
        return false;

    const Vehicle &v = model->getVehicle(sourceRow);

    QString pattern = m_filterPattern.toLower();
    return (QString::number(v.id).contains(pattern) ||
            v.type.toLower().contains(pattern) ||
            v.brand.toLower().contains(pattern) ||
            v.model.toLower().contains(pattern) ||
            QString::number(v.year).contains(pattern) ||
            QString::number(v.weight).contains(pattern));
}