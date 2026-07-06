#ifndef VEHICLE_H
#define VEHICLE_H

#include <QString>
#include <QJsonObject>
#include <QJsonArray>

struct Vehicle
{
    int id;
    QString type;
    QString brand;
    QString model;
    int year;
    double weight;

    QJsonObject toJson() const;
    static Vehicle fromJson(const QJsonObject &obj);
};

#endif // VEHICLE_H