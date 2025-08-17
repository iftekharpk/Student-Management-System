#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->tableWidget->setColumnCount(3);
    QStringList headers = {"Name", "Roll", "Department"};
    ui->tableWidget->setHorizontalHeaderLabels(headers);
    ui->tableWidget->horizontalHeader()->setStretchLastSection(true);
    ui->tableWidget->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableWidget->setEditTriggers(QAbstractItemView::NoEditTriggers);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::addRow(const QString &name, const QString &roll, const QString &dept)
{
    int row = ui->tableWidget->rowCount();
    ui->tableWidget->insertRow(row);
    ui->tableWidget->setItem(row, 0, new QTableWidgetItem(name));
    ui->tableWidget->setItem(row, 1, new QTableWidgetItem(roll));
    ui->tableWidget->setItem(row, 2, new QTableWidgetItem(dept));
}

void MainWindow::on_btnAdd_clicked()
{
    const QString name = ui->txtName->text().trimmed();
    const QString roll = ui->txtRoll->text().trimmed();
    const QString dept = ui->txtDepartment->text().trimmed();

    if (name.isEmpty() || roll.isEmpty() || dept.isEmpty()) {
        QMessageBox::warning(this, "Validation", "Please fill all fields.");
        return;
    }
    // duplicate check by Roll
    for (int i=0; i<ui->tableWidget->rowCount(); ++i) {
        if (ui->tableWidget->item(i,1)->text().compare(roll, Qt::CaseInsensitive) == 0) {
            QMessageBox::warning(this, "Duplicate", "A student with this Roll already exists.");
            return;
        }
    }
    addRow(name, roll, dept);
    ui->txtName->clear();
    ui->txtRoll->clear();
    ui->txtDepartment->clear();
    ui->txtName->setFocus();
}

void MainWindow::on_btnDelete_clicked()
{
    const int row = ui->tableWidget->currentRow();
    if (row >= 0) {
        ui->tableWidget->removeRow(row);
    } else {
        QMessageBox::information(this, "Delete", "Select a row to delete.");
    }
}

void MainWindow::on_btnSearch_clicked()
{
    const QString roll = ui->txtRoll->text().trimmed();
    if (roll.isEmpty()) {
        QMessageBox::information(this, "Search", "Enter a Roll to search.");
        return;
    }
    for (int i=0; i<ui->tableWidget->rowCount(); ++i) {
        if (ui->tableWidget->item(i,1)->text().compare(roll, Qt::CaseInsensitive) == 0) {
            ui->tableWidget->selectRow(i);
            ui->tableWidget->scrollToItem(ui->tableWidget->item(i,0));
            return;
        }
    }
    QMessageBox::information(this, "Search", "No student found with this Roll.");
}
