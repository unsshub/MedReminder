#include "SettingsDialog.h"
#include <QDialogButtonBox>
#include <QMessageBox>

SettingsDialog::SettingsDialog(int currentInterval, int currentMaxNotif, QWidget *parent) : QDialog(parent) {
    setWindowTitle("App Settings");
    resize(300, 150);

    intervalSpinBox = new QSpinBox(this);
    intervalSpinBox->setMinimum(1);
    intervalSpinBox->setMaximum(1440); // Max 24 hours in minutes
    intervalSpinBox->setSuffix(" minutes");
    intervalSpinBox->setValue(currentInterval);

    maxNotifSpinBox = new QSpinBox(this);
    maxNotifSpinBox->setMinimum(1);
    maxNotifSpinBox->setMaximum(100); // Let them be notified up to 100 times
    maxNotifSpinBox->setValue(currentMaxNotif);

    QFormLayout *formLayout = new QFormLayout(this);
    formLayout->addRow("Check schedule every:", intervalSpinBox);
    formLayout->addRow("Max notifications per med/day:", maxNotifSpinBox);

    QDialogButtonBox *buttonBox = new QDialogButtonBox(QDialogButtonBox::Save | QDialogButtonBox::Cancel, this);
    formLayout->addRow(buttonBox);

    connect(buttonBox, &QDialogButtonBox::accepted, this, &SettingsDialog::onSaveClicked);
    connect(buttonBox, &QDialogButtonBox::rejected, this, &QDialog::reject);
}

void SettingsDialog::onSaveClicked() {
    emit settingsChanged(intervalSpinBox->value(), maxNotifSpinBox->value());
    accept();
}
