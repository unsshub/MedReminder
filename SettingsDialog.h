#ifndef SETTINGSDIALOG_H
#define SETTINGSDIALOG_H

#include <QDialog>
#include <QSpinBox>
#include <QFormLayout>

class SettingsDialog : public QDialog {
    Q_OBJECT

public:
    explicit SettingsDialog(int currentInterval, int currentMaxNotif, QWidget *parent = nullptr);

signals:
    void settingsChanged(int checkIntervalMinutes, int maxNotifications);

private slots:
    void onSaveClicked();

private:
    QSpinBox *intervalSpinBox;
    QSpinBox *maxNotifSpinBox;
};

#endif // SETTINGSDIALOG_H
