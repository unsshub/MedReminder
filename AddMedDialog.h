#ifndef ADDMEDDIALOG_H
#define ADDMEDDIALOG_H

#include <QDialog>
#include <QLineEdit>
#include <QTimeEdit>
#include <QDateEdit>
#include <QSpinBox>
#include <QTextEdit>
#include "MedTracker.h"

class AddMedDialog : public QDialog {
    Q_OBJECT

public:
    explicit AddMedDialog(QWidget *parent = nullptr);

signals:
    void medicationAdded(const Medication& med);

private slots:
    void onAddClicked();

private:
    QLineEdit *nameInput;
    QTimeEdit *timeInput;
    QDateEdit *startDateInput;
    QSpinBox *intervalInput;
    QTextEdit *noteInput;
};

#endif // ADDMEDDIALOG_H
