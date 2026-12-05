#ifndef PROJECTDATA_H
#define PROJECTDATA_H

#include <QDateTime>
#include <QList>
#include <QString>

struct ProjectItem
{
    QString title;
    QString comment;
    int priority = 0;
    QDateTime created;
};

class ProjectData
{
public:
    QList<ProjectItem> items;
    QString lastDirectory;

    static QString storageDirectory();
    static QString defaultJsonPath();

    bool saveJson(const QString &path, QString *error = nullptr) const;
    bool loadJson(const QString &path, QString *error = nullptr);
    bool exportText(const QString &path, QString *error = nullptr) const;
    bool importText(const QString &path, QString *error = nullptr);
    bool saveBinary(const QString &path, QString *error = nullptr) const;
    bool loadBinary(const QString &path, QString *error = nullptr);

private:
    static void setError(QString *error, const QString &text);
};

#endif
