#include "MainWindow.h"
#include "AddMedDialog.h"
#include "SettingsDialog.h" // NEW
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QCloseEvent>
#include <QMessageBox>

MainWindow::MainWindow(MedTracker *tracker, QWidget *parent) 
    : QMainWindow(parent), tracker(tracker) {
    
    setWindowTitle("Medication Reminder");
    resize(450, 500);

    listWidget = new QListWidget(this);
    
    addButton = new QPushButton("Add Medication", this);
    deleteButton = new QPushButton("Delete Selected", this);
    settingsButton = new QPushButton("⚙ Settings", this); // NEW

    addButton->setStyleSheet("padding: 10px; font-size: 14px;");
    deleteButton->setStyleSheet("padding: 10px; font-size: 14px;");
    settingsButton->setStyleSheet("padding: 10px; font-size: 14px;");

    // Bottom button layout
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    buttonLayout->addWidget(addButton);
    buttonLayout->addWidget(deleteButton);
    buttonLayout->addWidget(settingsButton); // NEW

    QWidget *centralWidget = new QWidget(this);
    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);
    mainLayout->addWidget(listWidget);
    mainLayout->addLayout(buttonLayout);
    setCentralWidget(centralWidget);

    connect(addButton, &QPushButton::clicked, this, &MainWindow::openAddDialog);
    connect(deleteButton, &QPushButton::clicked, this, &MainWindow::deleteSelectedMed);
    connect(settingsButton, &QPushButton::clicked, this, &MainWindow::openSettings); // NEW

    for (const auto& med : tracker->getMedications()) {
        addItemToUI(med);
    }
}

void MainWindow::closeEvent(QCloseEvent *event) {
    this->hide();
    event->ignore();
}

void MainWindow::openAddDialog() {
    AddMedDialog dialog(this);
    connect(&dialog, &AddMedDialog::medicationAdded, this, [this](const Medication &med) {
        tracker->addMedication(med);
        addItemToUI(med);
    });
    dialog.exec();
}

void MainWindow::deleteSelectedMed() {
    int currentRow = listWidget->currentRow();
    if (currentRow < 0) {
        QMessageBox::information(this, "Nothing Selected", "Please select a medication from the list to delete it.");
        return;
    }
    QMessageBox::StandardButton reply;
    reply = QMessageBox::question(this, "Delete Medication", "Are you sure you want to delete this medication?",
                                  QMessageBox::Yes | QMessageBox::No);
    if (reply == QMessageBox::Yes) {
        QListWidgetItem *item = listWidget->takeItem(currentRow);
        delete item;
        tracker->removeMedication(currentRow);
    }
}

// NEW: Open Settings Dialog
void MainWindow::openSettings() {
    // Pass current settings to the dialog
    SettingsDialog dialog(tracker->getCheckInterval(), tracker->getMaxNotifications(), this);
    
    // When settings are saved, update the tracker
    connect(&dialog, &SettingsDialog::settingsChanged, [this](int interval, int maxNotif) {
        tracker->updateCheckInterval(interval);
        tracker->updateMaxNotifications(maxNotif);
    });
    
    dialog.exec();
}

void MainWindow::addItemToUI(const Medication &med) {
    QString intervalText = (med.intervalDays == 0) ? "One time" : "Every " + QString::number(med.intervalDays) + " days";
    QString itemText = med.name + " | " + med.timeToTake.toString("hh:mm AP") + " | " + intervalText;
    if (!med.note.isEmpty()) itemText += " | Note: " + med.note;
    listWidget->addItem(itemText);
}
