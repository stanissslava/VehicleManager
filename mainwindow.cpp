#include "mainwindow.h"
#include "vehiclemodel.h"
#include "sortfilterproxymodel.h"
#include "addeditsialog.h"
#include <QTableView>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLineEdit>
#include <QLabel>
#include <QMessageBox>
#include <QFileDialog>
#include <QJsonDocument>
#include <QJsonArray>
#include <QFile>
#include <QTextStream>
#include <QHeaderView>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setupUI();
}

MainWindow::~MainWindow() {}

void MainWindow::setupUI()
{
    setWindowTitle("Менеджер транспортных средств");


    m_model = new VehicleModel(this);


    m_proxyModel = new SortFilterProxyModel(this);
    m_proxyModel->setSourceModel(m_model);


    m_tableView = new QTableView(this);
    m_tableView->setModel(m_proxyModel);
    m_tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_tableView->setSelectionMode(QAbstractItemView::SingleSelection);
    m_tableView->setSortingEnabled(true);  // включить сортировку по столбцам
    m_tableView->horizontalHeader()->setStretchLastSection(true);


    m_filterEdit = new QLineEdit(this);
    m_filterEdit->setPlaceholderText("Фильтр...");
    connect(m_filterEdit, &QLineEdit::textChanged, this, &MainWindow::onFilterChanged);


    QPushButton *addBtn = new QPushButton("Добавить", this);
    QPushButton *editBtn = new QPushButton("Редактировать", this);
    QPushButton *deleteBtn = new QPushButton("Удалить", this);
    QPushButton *saveBtn = new QPushButton("Сохранить", this);
    QPushButton *loadBtn = new QPushButton("Загрузить", this);

    connect(addBtn, &QPushButton::clicked, this, &MainWindow::onAdd);
    connect(editBtn, &QPushButton::clicked, this, &MainWindow::onEdit);
    connect(deleteBtn, &QPushButton::clicked, this, &MainWindow::onDelete);
    connect(saveBtn, &QPushButton::clicked, this, &MainWindow::onSave);
    connect(loadBtn, &QPushButton::clicked, this, &MainWindow::onLoad);


    QHBoxLayout *filterLayout = new QHBoxLayout;
    filterLayout->addWidget(new QLabel("Фильтр:", this));
    filterLayout->addWidget(m_filterEdit);

    QHBoxLayout *btnLayout = new QHBoxLayout;
    btnLayout->addWidget(addBtn);
    btnLayout->addWidget(editBtn);
    btnLayout->addWidget(deleteBtn);
    btnLayout->addStretch();
    btnLayout->addWidget(saveBtn);
    btnLayout->addWidget(loadBtn);

    QVBoxLayout *mainLayout = new QVBoxLayout;
    mainLayout->addLayout(filterLayout);
    mainLayout->addWidget(m_tableView);
    mainLayout->addLayout(btnLayout);

    QWidget *centralWidget = new QWidget(this);
    centralWidget->setLayout(mainLayout);
    setCentralWidget(centralWidget);

}

void MainWindow::onFilterChanged(const QString &text)
{
    m_proxyModel->setFilterString(text);
}

void MainWindow::onAdd()
{
    AddEditDialog dlg(this);
    if (dlg.exec() == QDialog::Accepted) {
        Vehicle v = dlg.getVehicle();
        // Присваиваем новый ID
        if (!m_model->vehicles().isEmpty())
            v.id = m_model->vehicles().last().id + 1;
        else
            v.id = 1;
        m_model->addVehicle(v);
    }
}

void MainWindow::onEdit()
{
    QModelIndex current = m_tableView->currentIndex();
    if (!current.isValid()) {
        QMessageBox::warning(this, "Ошибка", "Выберите запись для редактирования.");
        return;
    }

    QModelIndex srcIndex = m_proxyModel->mapToSource(current);
    int row = srcIndex.row();
    Vehicle v = m_model->getVehicle(row);

    AddEditDialog dlg(this);
    dlg.setVehicle(v);
    if (dlg.exec() == QDialog::Accepted) {
        Vehicle newV = dlg.getVehicle();
        newV.id = v.id; // сохраняем ID
        m_model->updateVehicle(row, newV);
    }
}

void MainWindow::onDelete()
{
    QModelIndex current = m_tableView->currentIndex();
    if (!current.isValid()) {
        QMessageBox::warning(this, "Ошибка", "Выберите запись для удаления.");
        return;
    }
    QModelIndex srcIndex = m_proxyModel->mapToSource(current);
    int row = srcIndex.row();

    if (confirmAction("Удалить выбранную запись?")) {
        m_model->removeRows(row, 1);
    }
}

void MainWindow::onSave()
{
    QString fileName = QFileDialog::getSaveFileName(this,
                                                    "Сохранить данные",
                                                    "",
                                                    "JSON файлы (*.json)");
    if (fileName.isEmpty())
        return;
    saveToFile(fileName);
}

void MainWindow::onLoad()
{
    QString fileName = QFileDialog::getOpenFileName(this,
                                                    "Загрузить данные",
                                                    "",
                                                    "JSON файлы (*.json)");
    if (fileName.isEmpty())
        return;
    loadFromFile(fileName);
}

bool MainWindow::confirmAction(const QString &message)
{
    QMessageBox::StandardButton reply;
    reply = QMessageBox::question(this, "Подтверждение", message,
                                  QMessageBox::Yes | QMessageBox::No);
    return reply == QMessageBox::Yes;
}

void MainWindow::loadFromFile(const QString &fileName)
{
    QFile file(fileName);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::critical(this, "Ошибка", "Не удалось открыть файл для чтения.");
        return;
    }
    QString content = file.readAll();
    file.close();

    QJsonDocument doc = QJsonDocument::fromJson(content.toUtf8());
    if (!doc.isArray()) {
        QMessageBox::critical(this, "Ошибка", "Некорректный формат файла.");
        return;
    }

    QJsonArray array = doc.array();
    QList<Vehicle> vehicles;
    for (const auto &item : array) {
        if (item.isObject()) {
            Vehicle v = Vehicle::fromJson(item.toObject());
            vehicles.append(v);
        }
    }
    m_model->setVehicles(vehicles);
    QMessageBox::information(this, "Успешно", QString("Загружено %1 записей.").arg(vehicles.size()));
}

void MainWindow::saveToFile(const QString &fileName)
{
    QJsonArray array;
    for (const Vehicle &v : m_model->vehicles()) {
        array.append(v.toJson());
    }

    QJsonDocument doc(array);
    QByteArray data = doc.toJson();

    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::critical(this, "Ошибка", "Не удалось открыть файл для записи.");
        return;
    }
    QTextStream stream(&file);
    stream << data;
    file.close();

    QMessageBox::information(this, "Успешно", "Данные сохранены.");
}