#ifndef VEHICLEMODEL_H
#define VEHICLEMODEL_H

#include <QAbstractTableModel>
#include <QList>
#include "vehicle.h"

class VehicleModel : public QAbstractTableModel
{
    Q_OBJECT

public:
    explicit VehicleModel(QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    int columnCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;


    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    bool setData(const QModelIndex &index, const QVariant &value, int role = Qt::EditRole) override;
    Qt::ItemFlags flags(const QModelIndex &index) const override;

    bool insertRows(int row, int count, const QModelIndex &parent = QModelIndex()) override;
    bool removeRows(int row, int count, const QModelIndex &parent = QModelIndex()) override;

    const QList<Vehicle>& vehicles() const { return m_vehicles; }
    void setVehicles(const QList<Vehicle> &vehicles);

    void addVehicle(const Vehicle &vehicle);
    void updateVehicle(int row, const Vehicle &vehicle);
    Vehicle getVehicle(int row) const;

private:
    QList<Vehicle> m_vehicles;
    QStringList m_headers;
};

#endif // VEHICLEMODEL_H