#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QListWidget>
#include <QPushButton>
#include "MedTracker.h"

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(MedTracker *tracker, QWidget *parent = nullptr);
    void closeEvent(QCloseEvent *event) override;

private slots:
    void openAddDialog();
    void deleteSelectedMed();
    void openSettings(); // NEW

private:
    void addItemToUI(const Medication &med);
    MedTracker *tracker;
    QListWidget *listWidget;
    QPushButton *addButton;
    QPushButton *deleteButton;
    QPushButton *settingsButton; // NEW
};

#endif // MAINWINDOW_H
