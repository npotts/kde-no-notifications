#include <QCoreApplication>
#include <QCommandLineParser>
#include <QDir>
#include <QDirIterator>
#include <QDebug>
#include <QSet>
#include <QStandardPaths>

#include <notificationmanager/settings.h>

using Settings = NotificationManager::Settings;

static Settings::NotificationBehaviors disabled() { return {}; }
static Settings::NotificationBehaviors enabled() { return Settings::ShowPopups | Settings::ShowPopupsInDoNotDisturbMode | Settings::ShowInHistory | Settings::ShowBadges; }

// Discover KDE notification service identifiers from notifyrc files.
static QStringList discoverServices() {
    QSet<QString> services;

    for (const QString &location : QStandardPaths::standardLocations(QStandardPaths::GenericDataLocation)) {
        for (const QString &version : {QStringLiteral("knotifications6"), QStringLiteral("knotifications5")}) {
            QDir dir(location + "/" + version);
            for (const QString &file : dir.entryList({"*.notifyrc"}, QDir::Files)) {
                services.insert( QFileInfo(file).completeBaseName());
            }
        }
    }
    return services.values();
}

int main(int argc, char *argv[]) {
    QCoreApplication app(argc, argv);
    Settings settings;
    const QStringList args = app.arguments();

    if (args.size() < 2) {
        qInfo() << "Usage:";
        qInfo() << "  kde-notifications list";
        qInfo() << "  kde-notifications disable-all";
        qInfo() << "  kde-notifications enable-all";
        qInfo() << "  kde-notifications disable APP";
        qInfo() << "  kde-notifications enable APP";
        qInfo() << "  kde-notifications disable-service SERVICE";
        qInfo() << "  kde-notifications enable-service SERVICE";
        return 1;
    }

    const QString command = args[1];
    const QStringList applications = settings.knownApplications();
    const QStringList services = discoverServices();

    if (command == "list") {
        qInfo() << "Applications:";
        for (const QString &name : applications) qInfo().noquote() << "  " << name;

        qInfo() << "\nServices:";
        for (const QString &name : services) qInfo().noquote() << "  " << name;

        return 0;
    }

    if (command == "disable-all" || command == "enable-all") {

        const auto behavior = command == "disable-all" ? disabled() : enabled();

        for (const QString &name : applications) settings.setApplicationBehavior(name, behavior);
        for (const QString &name : services) settings.setServiceBehavior(name, behavior);

        settings.setBadgesInTaskManager(command == "enable-all");
        settings.setJobsInNotifications(command == "enable-all");
        settings.setLowPriorityPopups(command == "enable-all");
        settings.setLowPriorityHistory(command == "enable-all");
        settings.setNotificationSoundsInhibited(command == "disable-all");
        settings.save();
        return 0;
    }

    if (args.size() < 3) {
        qWarning() << "Missing application/service identifier";
        return 1;
    }

    const QString name = args[2];

    if (command == "enable" || command == "disable") {
        settings.setApplicationBehavior(
            name,
            command == "enable" ? enabled() : disabled()
        );
    }
    else if (command == "enable-service" ||
             command == "disable-service") {
        settings.setServiceBehavior(
            name,
            command == "enable-service" ? enabled() : disabled()
        );
    }
    else {
        qWarning() << "Unknown command:" << command;
        return 1;
    }

    settings.save();
    qInfo() << "Updated:" << name;

    return 0;
}

