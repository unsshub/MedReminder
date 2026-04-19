#include "AddMedDialog.h"
#include <QFormLayout>
#include <QDialogButtonBox>
#include <QMessageBox>

AddMedDialog::AddMedDialog(QWidget *parent) : QDialog(parent) {
    setWindowTitle("Add New Medication");
    resize(300, 250);

    // Create input fields
    nameInput = new QLineEdit(this);
    timeInput = new QTimeEdit(QTime::currentTime(), this);
    startDateInput = new QDateEdit(QDate::currentDate(), this);
    startDateInput->setCalendarPopup(true); // Makes it easy to pick a date
    intervalInput = new QSpinBox(this);
    intervalInput->setMinimum(0);
    intervalInput->setSuffix(" days (0 = One time)");
    intervalInput->setValue(1); // Default to every day
    noteInput = new QTextEdit(this);

    // Create form layout
    QFormLayout *formLayout = new QFormLayout(this);
    formLayout->addRow("Medicine Name:", nameInput);
    formLayout->addRow("Time to Take:", timeInput);
    formLayout->addRow("Start Date:", startDateInput);
    formLayout->addRow("Interval:", intervalInput);
    formLayout->addRow("Notes:", noteInput);

    // Create OK and Cancel buttons
    QDialogButtonBox *buttonBox = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    formLayout->addRow(buttonBox);

    // Connect buttons
    connect(buttonBox, &QDialogButtonBox::accepted, this, &AddMedDialog::onAddClicked);
    connect(buttonBox, &QDialogButtonBox::rejected, this, &QDialog::reject);
}

void AddMedDialog::onAddClicked() {
    if (nameInput->text().isEmpty()) {
        QMessageBox::warning(this, "Error", "Please enter a medicine name.");
        return;
    }

    // Create the Medication struct from user input
    Medication med;
    med.name = nameInput->text();
    med.timeToTake = timeInput->time();
    med.startDate = startDateInput->date();
    med.intervalDays = intervalInput->value();
    med.note = noteInput->toPlainText();

    // Emit signal to send data to the main app
    emit medicationAdded(med);

    // Close the dialog
    accept();
}
