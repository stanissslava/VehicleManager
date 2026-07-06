#include "vehiclemodel.h"

VehicleModel::VehicleModel(QObject *parent)
    : QAbstractTableModel(parent)
{
    m_headers << "ID" << "Тип" << "Марка" << "Модель" << "Год" << "Вес";
}

int VehicleModel::rowCount(const QModelIndex &/*parent*/) const
{
    return m_vehicles.size();
}

int VehicleModel::columnCount(const QModelIndex &/*parent*/) const
{
    return m_headers.size();
}

QVariant VehicleModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (role == Qt::DisplayRole && orientation == Qt::Horizontal)
        return m_headers.value(section);
    return QVariant();
}

QVariant VehicleModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid())
        return QVariant();

    const Vehicle &v = m_vehicles.at(index.row());

    if (role == Qt::DisplayRole || role == Qt::EditRole) {
        switch (index.column()) {
        case 0: return v.id;
        case 1: return v.type;
        case 2: return v.brand;
        case 3: return v.model;
        case 4: return v.year;
        case 5: return v.weight;
        }
    }
    return QVariant();
}

bool VehicleModel::setData(const QModelIndex &index, const QVariant &value, int role)
{
    if (!index.isValid() || role != Qt::EditRole)
        return false;

    Vehicle &v = m_vehicles[index.row()];
    switch (index.column()) {
    case 0: v.id = value.toInt(); break;
    case 1: v.type = value.toString(); break;
    case 2: v.brand = value.toString(); break;
    case 3: v.model = value.toString(); break;
    case 4: v.year = value.toInt(); break;
    case 5: v.weight = value.toDouble(); break;
    default: return false;
    }
    emit dataChanged(index, index, {role});
    return true;
}

Qt::ItemFlags VehicleModel::flags(const QModelIndex &index) const
{
    if (!index.isValid())
        return Qt::NoItemFlags;
    return Qt::ItemIsSelectable | Qt::ItemIsEnabled | Qt::ItemIsEditable;
}

bool VehicleModel::insertRows(int row, int count, const QModelIndex &parent)
{
    beginInsertRows(parent, row, row + count - 1);
    for (int i = 0; i < count; ++i) {
        Vehicle v;
        v.id = m_vehicles.isEmpty() ? 1 : m_vehicles.last().id + 1;
        m_vehicles.insert(row + i, v);
    }
    endInsertRows();
    return true;
}

bool VehicleModel::removeRows(int row, int count, const QModelIndex &parent)
{
    beginRemoveRows(parent, row, row + count - 1);
    for (int i = 0; i < count; ++i)
        m_vehicles.removeAt(row);
    endRemoveRows();
    return true;
}

void VehicleModel::setVehicles(const QList<Vehicle> &vehicles)
{
    beginResetModel();
    m_vehicles = vehicles;
    endResetModel();
}

void VehicleModel::addVehicle(const Vehicle &vehicle)
{
    beginInsertRows(QModelIndex(), rowCount(), rowCount());
    m_vehicles.append(vehicle);
    endInsertRows();
}

void VehicleModel::updateVehicle(int row, const Vehicle &vehicle)
{
    if (row < 0 || row >= m_vehicles.size())
        return;
    m_vehicles[row] = vehicle;
    emit dataChanged(index(row, 0), index(row, columnCount()-1));
}

Vehicle VehicleModel::getVehicle(int row) const
{
    return m_vehicles.value(row);
}