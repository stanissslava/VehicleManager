#include "vehicle.h"

QJsonObject Vehicle::toJson() const
{
    QJsonObject obj;
    obj["id"] = id;
    obj["type"] = type;
    obj["brand"] = brand;
    obj["model"] = model;
    obj["year"] = year;
    obj["weight"] = weight;
    return obj;
}

Vehicle Vehicle::fromJson(const QJsonObject &obj)
{
    Vehicle v;
    v.id = obj["id"].toInt();
    v.type = obj["type"].toString();
    v.brand = obj["brand"].toString();
    v.model = obj["model"].toString();
    v.year = obj["year"].toInt();
    v.weight = obj["weight"].toDouble();
    return v;
}