#include "addeditsialog.h"
#include <QVBoxLayout>
#include <QFormLayout>
#include <QLineEdit>
#include <QSpinBox>
#include <QDoubleSpinBox>
#include <QPushButton>
#include <QLabel>

AddEditDialog::AddEditDialog(QWidget *parent)
    : QDialog(parent)
{
    setupUI();
}

void AddEditDialog::setupUI()
{
    setWindowTitle("Добавить/редактировать запись");

    m_typeEdit = new QLineEdit(this);
    m_brandEdit = new QLineEdit(this);
    m_modelEdit = new QLineEdit(this);
    m_yearSpin = new QSpinBox(this);
    m_yearSpin->setRange(1900, 2100);
    m_weightSpin = new QDoubleSpinBox(this);
    m_weightSpin->setRange(0, 1000000);
    m_weightSpin->setSuffix(" кг");

    QFormLayout *formLayout = new QFormLayout;
    formLayout->addRow("Тип:", m_typeEdit);
    formLayout->addRow("Марка:", m_brandEdit);
    formLayout->addRow("Модель:", m_modelEdit);
    formLayout->addRow("Год выпуска:", m_yearSpin);
    formLayout->addRow("Вес:", m_weightSpin);

    QPushButton *okBtn = new QPushButton("OK", this);
    QPushButton *cancelBtn = new QPushButton("Отмена", this);
    connect(okBtn, &QPushButton::clicked, this, &QDialog::accept);
    connect(cancelBtn, &QPushButton::clicked, this, &QDialog::reject);

    QHBoxLayout *btnLayout = new QHBoxLayout;
    btnLayout->addStretch();
    btnLayout->addWidget(okBtn);
    btnLayout->addWidget(cancelBtn);

    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->addLayout(formLayout);
    mainLayout->addLayout(btnLayout);
}

void AddEditDialog::setVehicle(const Vehicle &vehicle)
{
    m_typeEdit->setText(vehicle.type);
    m_brandEdit->setText(vehicle.brand);
    m_modelEdit->setText(vehicle.model);
    m_yearSpin->setValue(vehicle.year);
    m_weightSpin->setValue(vehicle.weight);
}

Vehicle AddEditDialog::getVehicle() const
{
    Vehicle v;
    v.type = m_typeEdit->text().trimmed();
    v.brand = m_brandEdit->text().trimmed();
    v.model = m_modelEdit->text().trimmed();
    v.year = m_yearSpin->value();
    v.weight = m_weightSpin->value();

    return v;
}