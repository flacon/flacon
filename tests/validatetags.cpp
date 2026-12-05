/* BEGIN_COMMON_COPYRIGHT_HEADER
 * (c)LGPL2+
 *
 * Flacon - audio File Encoder
 * https://github.com/flacon/flacon
 *
 * Copyright: 2026
 *   Alexander Sokoloff <sokoloff.a@gmail.com>
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Lesser General Public
 * License as published by the Free Software Foundation; either
 * version 2.1 of the License, or (at your option) any later version.

* This library is distributed in the hope that it will be useful,
* but WITHOUT ANY WARRANTY; without even the implied warranty of
* MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
* Lesser General Public License for more details.

 * You should have received a copy of the GNU Lesser General Public
 * License along with this library; if not, write to the Free Software
 * Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston, MA  02110-1301  USA
 *
 * END_COMMON_COPYRIGHT_HEADER */

#include "validatetags.h"
#include <QTest>
#include <taglib/fileref.h>
#include <taglib/tag.h>
#include <taglib/taglib.h>
#include <taglib/tpropertymap.h>
#include "../types.h"
#include "tools.h"

static QByteArray getTag(const TagLib::PropertyMap &properties, const char *key)
{
    if (properties.contains(key) && !properties[key].isEmpty()) {
        const TagLib::String str = properties[key].front();
        if (str.isLatin1()) {
            TagLib::ByteVector bv = str.data(TagLib::String::Latin1);
            return QByteArray(bv.data(), static_cast<int>(bv.size()));
        }

        TagLib::ByteVector bv = str.data(TagLib::String::UTF8);
        return QByteArray(bv.data(), static_cast<int>(bv.size()));
    }
    return QByteArray();
}

/**************************************
 *
 **************************************/
static QByteArray trimmCueSheet(const QByteArray &cue)
{
    QByteArray res;
    for (QByteArray line1 : cue.split('\n')) {
        for (QByteArray line : line1.split('/')) {
            line = line.trimmed();
            if (!line.isEmpty()) {
                res += line;
                res += '\n';
            }
        }
    }

    return res;
}

/**************************************
 *
 **************************************/
void validateTags(const QString &filePath, const QMap<QString, QVariant> &expectedTags)
{
#ifdef Q_OS_WIN
    TagLib::FileRef f(filePath.toStdWString().c_str());
#else
    TagLib::FileRef f(filePath.toLocal8Bit().constData());
#endif

    if (f.isNull() || !f.file() || !f.file()->isValid()) {
        QFAIL(QStringLiteral("Can't open audio file '%1'").arg(filePath).toLocal8Bit());
    }

    TagLib::PropertyMap properties = f.file()->properties();

    bool tagsError = false;
    try {
        foreach (QString tag, expectedTags.keys()) {

            QVariant actual = getTag(properties, tag.toUpper().toUtf8());
            QVariant expect = expectedTags.value(tag);

            if (tag == "CUESHEET") {
                actual = '\n' + trimmCueSheet(actual.toByteArray());
                expect = '\n' + trimmCueSheet(expect.toByteArray());
            }

            if (QString::fromLocal8Bit(actual.toByteArray()) != QString::fromLocal8Bit(expect.toByteArray())) {
                qDebug() << " =======================================";
                for (auto it = properties.begin(); it != properties.end(); ++it) {
                    qDebug() << " *" << it->first.toCString() << it->second.toString(" ").toCString(true);
                }
                qDebug() << " =======================================";

                qWarning().noquote() << "Compared values are not the same:";
                qWarning().noquote() << "    File: " << filePath;
                qWarning().noquote() << "    Tag:  " << tag;
                qWarning().noquote() << "";
                qWarning().noquote() << "    Actual type  :" << actual.typeName();
                qWarning().noquote() << "    Expected type:" << expect.typeName();
                qWarning().noquote() << "    Actual str   :" << QString::fromLocal8Bit(actual.toByteArray());
                qWarning().noquote() << "    Expected str :" << QString::fromLocal8Bit(expect.toByteArray());
                qWarning().noquote() << "    Actual hex   :" << actual.toByteArray().toHex(' ').data();
                qWarning().noquote() << "    Expected hex :" << expect.toByteArray().toHex(' ').data();
                tagsError = true;
            }
        }
    }
    catch (const FlaconError &err) {
        QFAIL(err.what());
    }

    if (tagsError) {
        QFAIL(QString("Some tags not the same. [%1]").arg(expectedTags.keys().join(' ')).toLocal8Bit());
    }
}

/**************************************
 *
 **************************************/
QVariant readTag(const QString &filePath, const QString &tag)
{
    if (!QFile::exists(filePath)) {
        FAIL(QStringLiteral("File not exist '%1'").arg(filePath).toLocal8Bit());
        return {};
    }

#ifdef Q_OS_WIN
    TagLib::FileRef f(filePath.toStdWString().c_str());
#else
    TagLib::FileRef f(filePath.toLocal8Bit().constData());
#endif

    if (f.isNull() || !f.file() || !f.file()->isValid()) {
        FAIL(QStringLiteral("Can't open audio file '%1'").arg(filePath).toLocal8Bit());
        return {};
    }

    TagLib::PropertyMap properties = f.file()->properties();

    return getTag(properties, tag.toUtf8());
}

/**************************************
 *
 **************************************/
void dumpTags(const QString &filePath)
{
    if (!QFile::exists(filePath)) {
        QFAIL(QStringLiteral("File not exist '%1'").arg(filePath).toLocal8Bit());
    }

#ifdef Q_OS_WIN
    TagLib::FileRef f(filePath.toStdWString().c_str());
#else
    TagLib::FileRef f(filePath.toLocal8Bit().constData());
#endif

    if (f.isNull() || !f.file() || !f.file()->isValid()) {
        QFAIL(QStringLiteral("Can't open audio file '%1'").arg(filePath).toLocal8Bit());
    }

    TagLib::PropertyMap properties = f.file()->properties();
    qDebug() << " =======================================";
    qDebug().noquote() << " TagLib version:" << QString("%1.%2.%3").arg(TAGLIB_MAJOR_VERSION).arg(TAGLIB_MINOR_VERSION).arg(TAGLIB_PATCH_VERSION);

    for (auto it = properties.begin(); it != properties.end(); ++it) {
        qDebug() << " *" << it->first.toCString() << it->second.toString(" ").toCString(true);
    }
    qDebug() << " =======================================";
}
