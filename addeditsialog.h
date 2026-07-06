#ifndef ADDEDITDIALOG_H
#define ADDEDITDIALOG_H

#include <QDialog>
#include "vehicle.h"

class QLineEdit;
class QComboBox;
class QSpinBox;
class QDoubleSpinBox;
class QPushButton;

class AddEditDialog : public QDialog
{
    Q_OBJECT
public:
    explicit AddEditDialog(QWidget *parent = nullptr);

    void setVehicle(const Vehicle &vehicle);
    Vehicle getVehicle() const;

private:
    QLineEdit   *m_typeEdit;
    QLineEdit   *m_brandEdit;
    QLineEdit   *m_modelEdit;
    QSpinBox    *m_yearSpin;
    QDoubleSpinBox *m_weightSpin;

    void setupUI();
};

#endif // ADDEDITDIALOG_H