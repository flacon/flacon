#ifndef VALIDATETAGS_H
#define VALIDATETAGS_H

#include <QString>
#include <QMap>
#include <QVariant>

void     validateTags(const QString &filePath, const QMap<QString, QVariant> &expectedTags);
QVariant readTag(const QString &filePath, const QString &tag);

#endif // VALIDATETAGS_H
