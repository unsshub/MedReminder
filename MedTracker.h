#ifndef MEDTRACKER_H
#define MEDTRACKER_H

#include <QObject>
#include <QTimer>
#include <QString>
#include <QTime>
#include <QDate>
#include <QList>
#include <QSystemTrayIcon>
#include <QMap>
#include <QSettings>

struct Medication {
    QString name;
    QTime timeToTake;
    QDate startDate;
    int intervalDays;
    QString note;
};

class MedTracker : public QObject {
    Q_OBJECT

public:
    explicit MedTracker(QSystemTrayIcon *trayIcon, QObject *parent = nullptr);

    void addMedication(const Medication& med);
    void removeMedication(int index);
    QList<Medication> getMedications() const; 
    void checkSchedule();
    
    void updateAutoStart(); // CHANGED: Now turns autostart on/off based on list

    void updateCheckInterval(int minutes);
    void updateMaxNotifications(int max);
    int getCheckInterval() const;
    int getMaxNotifications() const;

public slots:
    void saveMedications(); 

private:
    void loadMedications(); 
    QString getFilePath() const; 

    QList<Medication> medications;
    QTimer *timer;
    QSystemTrayIcon *trayIcon;
    
    int maxNotifications;
    QMap<QString, int> notifiedCount;

    QSettings settings;
};

#endif // MEDTRACKER_H
