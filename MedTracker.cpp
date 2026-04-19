#include "MedTracker.h"
#include <QDebug>
#include <QFile>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QStandardPaths>
#include <QDir>
#include <QCoreApplication>
#include <QTextStream>

MedTracker::MedTracker(QSystemTrayIcon *trayIcon, QObject *parent) 
    : QObject(parent), trayIcon(trayIcon), settings("MyApps", "MedReminder") { 
    
    maxNotifications = settings.value("MaxNotifications", 1).toInt();
    int intervalMinutes = settings.value("CheckInterval", 1).toInt();

    loadMedications();

    timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &MedTracker::checkSchedule);
    timer->start(intervalMinutes * 60000);
    
    checkSchedule();
}

QString MedTracker::getFilePath() const {
    QString dataPath = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir dir(dataPath);
    if (!dir.exists()) dir.mkpath(".");
    return dataPath + "/medications.json";
}

void MedTracker::addMedication(const Medication& med) {
    medications.append(med);
    saveMedications();
    updateAutoStart(); // CHANGED: Update autostart status when list changes
}

void MedTracker::removeMedication(int index) {
    if (index >= 0 && index < medications.size()) {
        medications.removeAt(index);
        saveMedications();
        updateAutoStart(); // CHANGED: Update autostart status when list changes
    }
}

QList<Medication> MedTracker::getMedications() const { return medications; }

void MedTracker::updateCheckInterval(int minutes) {
    settings.setValue("CheckInterval", minutes);
    timer->setInterval(minutes * 60000);
}

void MedTracker::updateMaxNotifications(int max) {
    settings.setValue("MaxNotifications", max);
    maxNotifications = max;
}

int MedTracker::getCheckInterval() const { return settings.value("CheckInterval", 1).toInt(); }
int MedTracker::getMaxNotifications() const { return settings.value("MaxNotifications", 1).toInt(); }

void MedTracker::saveMedications() {
    QJsonArray medArray;
    for (const auto& med : medications) {
        QJsonObject medObj;
        medObj["name"] = med.name;
        medObj["timeToTake"] = med.timeToTake.toString("hh:mm");
        medObj["startDate"] = med.startDate.toString("yyyy-MM-dd");
        medObj["intervalDays"] = med.intervalDays;
        medObj["note"] = med.note;
        medArray.append(medObj);
    }

    QJsonDocument doc(medArray);
    QFile file(getFilePath());
    if (file.open(QIODevice::WriteOnly)) { file.write(doc.toJson()); file.close(); }
}

void MedTracker::loadMedications() {
    QFile file(getFilePath());
    if (!file.exists()) return;
    if (file.open(QIODevice::ReadOnly)) {
        QByteArray data = file.readAll();
        file.close();
        QJsonDocument doc = QJsonDocument::fromJson(data);
        if (doc.isNull()) return;
        for (const QJsonValue& val : doc.array()) {
            QJsonObject medObj = val.toObject();
            Medication med;
            med.name = medObj["name"].toString();
            med.timeToTake = QTime::fromString(medObj["timeToTake"].toString(), "hh:mm");
            med.startDate = QDate::fromString(medObj["startDate"].toString(), "yyyy-MM-dd");
            med.intervalDays = medObj["intervalDays"].toInt();
            med.note = medObj["note"].toString();
            medications.append(med);
        }
    }
}

void MedTracker::checkSchedule() {
    QDate today = QDate::currentDate();
    QTime now = QTime::currentTime();

    for (const auto& med : medications) {
        bool shouldTakeToday = false;
        qint64 daysDiff = med.startDate.daysTo(today);
        
        // THIS ENFORCES THE EXACT START DATE! 
        // If today is BEFORE the start date, daysDiff is negative, and it skips.
        if (daysDiff < 0) continue; 

        if (med.intervalDays == 0) shouldTakeToday = (today == med.startDate);
        else shouldTakeToday = (daysDiff % med.intervalDays == 0);

        if (shouldTakeToday && now >= med.timeToTake) {
            QString medIdDate = med.name + "_" + med.timeToTake.toString("hh:mm") + "_" + today.toString("yyyy-MM-dd");
            int currentNotifCount = notifiedCount.value(medIdDate, 0);

            if (currentNotifCount < maxNotifications) {
                QString title = "Medication Reminder!";
                QString message;
                
                if (now > med.timeToTake.addSecs(120)) {
                    title = "MISSED DOSE!";
                    message = "You missed your scheduled time for: " + med.name;
                } else {
                    message = "Time to take: " + med.name;
                }

                if (!med.note.isEmpty()) message += "\nNote: " + med.note;
                if (trayIcon) trayIcon->showMessage(title, message);
                
                notifiedCount[medIdDate] = currentNotifCount + 1;
            }
        }
    }
}

// NEW SMART AUTOSTART LOGIC
void MedTracker::updateAutoStart() {
    QString autostartDir = QStandardPaths::writableLocation(QStandardPaths::ConfigLocation) + "/autostart";
    QDir dir(autostartDir);
    if (!dir.exists()) dir.mkpath(".");

    QString desktopFilePath = autostartDir + "/MedReminder.desktop";

    // If the medication list is EMPTY, DELETE the autostart file
    if (medications.isEmpty()) {
        if (QFile::exists(desktopFilePath)) {
            QFile::remove(desktopFilePath);
            qDebug() << "Autostart removed: No medications scheduled.";
        }
        return;
    }

    // If the medication list has items, CREATE the autostart file
    if (!QFile::exists(desktopFilePath)) {
        QFile desktopFile(desktopFilePath);
        if (desktopFile.open(QIODevice::WriteOnly)) {
            QTextStream stream(&desktopFile);
            stream << "[Desktop Entry]\n";
            stream << "Type=Application\n";
            stream << "Name=MedReminder\n";
            stream << "Exec=" << QCoreApplication::applicationFilePath() << "\n";
            stream << "Hidden=false\nNoDisplay=false\nX-GNOME-Autostart-enabled=true\n";
            desktopFile.close();
            qDebug() << "Autostart enabled: Medications are scheduled.";
        }
    }
}
