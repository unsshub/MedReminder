#include <QApplication>
#include <QSystemTrayIcon>
#include <QMenu>
#include <QAction>
#include "MedTracker.h"
#include "MainWindow.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    QCoreApplication::setOrganizationName("MyApps");
    QCoreApplication::setApplicationName("MedReminder");

    QApplication::setQuitOnLastWindowClosed(false);

    QSystemTrayIcon trayIcon;
    trayIcon.setToolTip("Medication Reminder");
    
    QMenu *trayMenu = new QMenu();
    QAction *showAction = trayMenu->addAction("Show Window");
    QAction *quitAction = trayMenu->addAction("Quit App");

    MedTracker tracker(&trayIcon);
    
    // CHANGED: Call the new updateAutoStart function
    // This will enable autostart only if medications exist in the save file
    tracker.updateAutoStart();

    MainWindow mainWindow(&tracker);

    QObject::connect(showAction, &QAction::triggered, &mainWindow, &MainWindow::show);
    QObject::connect(quitAction, &QAction::triggered, &app, &QCoreApplication::quit);

    trayIcon.setContextMenu(trayMenu);
    trayIcon.show();

    mainWindow.show();

    return app.exec();
}
