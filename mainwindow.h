#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QSortFilterProxyModel>

class QTableView;
class QPushButton;
class QLineEdit;
class VehicleModel;
class SortFilterProxyModel;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onAdd();
    void onEdit();
    void onDelete();
    void onSave();
    void onLoad();
    void onFilterChanged(const QString &text);

private:
    void setupUI();
    void loadFromFile(const QString &fileName);
    void saveToFile(const QString &fileName);
    bool confirmAction(const QString &message);

    VehicleModel *m_model;
    SortFilterProxyModel *m_proxyModel;
    QTableView *m_tableView;
    QLineEdit *m_filterEdit;
};

#endif // MAINWINDOW_H