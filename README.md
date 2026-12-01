# No more notifications.

In general, I really hate notifications.
They solve problems I have never had, and break distraction.
I dont want my local machine to act like a phone.
This tool disables all notification naturally without DND mode to stop stealing my attention.
This tool will *disable* all KDE6 notifications per-app, per-service, badges, jobs.
The defaults should be "never nag me" - not "nag by default".
This inverts the KDE way, but it works for me.

## Install


| Distro            | Asset                                         |
|-------------------|-----------------------------------------------|
| Ubuntu 26.04      | `kde-notifications-ubuntu-26.04-x86_64`       |
| Debian 13 (trixie)| `kde-notifications-debian-13-x86_64`          |
| RHEL / Alma / Rocky 10 | `kde-notifications-rhel-10-x86_64`       |
| Fedora 45         | `kde-notifications-fedora-45-x86_64`          |

```sh
ASSET=kde-notifications-ubuntu-26.04-x86_64
curl -fsSL -o kde-notifications  "https://github.com/npotts/kde-no-notifications/releases/latest/download/$ASSET"
chmod +x kde-notifications
./kde-notifications
```

The binaries link dynamically against the distro files, which should exist on a Plasma 6 desktop.

