
#include <QCoreApplication>
#include <QDir>
#include <QDirIterator>
#include <QFileInfo>
#include <QSet>
#include <QStandardPaths>
#include <QStringList>

#include <notificationmanager/settings.h>

using namespace NotificationManager;

int main(int argc, char *argv[]) {
    QCoreApplication app(argc, argv);
    Settings settings;
    const Settings::NotificationBehavior disabled{};

    // Disable all known applications.
    for (const QString &name : settings.knownApplications())
        settings.setApplicationBehavior(name, disabled);

    // Discover and disable all installed notification services.
    QSet<QString> services;

    for (const QString &location :
         QStandardPaths::standardLocations(
             QStandardPaths::GenericDataLocation)) {

        for (const QString &directory :{QStringLiteral("knotifications6"), QStringLiteral("knotifications5")}) {

            QDir dir(location + "/" + directory);

            for (const QString &file :dir.entryList({"*.notifyrc"}, QDir::Files)) services.insert(QFileInfo(file).completeBaseName());
        }
    }

    for (const QString &service : services) settings.setServiceBehavior(service, disabled);

    settings.setBadgesInTaskManager(false);
    settings.setJobsInNotifications(false);
    settings.setLowPriorityPopups(false);
    settings.setLowPriorityHistory(false);
    settings.setNotificationSoundsInhibited(true);

    settings.save();

    return 0;
}
