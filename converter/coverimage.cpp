/* BEGIN_COMMON_COPYRIGHT_HEADER
 * (c)LGPL2+
 *
 * Flacon - audio File Encoder
 * https://github.com/flacon/flacon
 *
 * Copyright: 2022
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

#include "coverimage.h"
#include <QObject>
#include <QFileInfo>
#include <QImageReader>
#include <QImageWriter>
#include <QBuffer>
#include "types.h"
#include <QQueue>
#include <QDir>
#include <QDebug>

#include <QLoggingCategory>
namespace {
Q_LOGGING_CATEGORY(LOG, "CoverImage")
}

/*******************************************
 https://doc.qt.io/qt-5/qimagereader.html#supportedImageFormats
 *******************************************/
static QString formatToMimeType(const QByteArray &format)
{
    QByteArray fmt = format.toUpper();
    // clang-format off
    if (fmt =="BMP")  return "image/bmp";               // Windows Bitmap
    if (fmt =="GIF")  return "image/gif";               // Graphic Interchange Format (optional)
    if (fmt =="JPG")  return "image/jpeg";              // Joint Photographic Experts Group
    if (fmt =="JPEG") return "image/jpeg";              // Joint Photographic Experts Group
    if (fmt =="PNG")  return "image/png";               // Portable Network Graphics
    if (fmt =="PBM")  return "image/x-portable-bitmap"; // Portable Bitmap
    if (fmt =="PGM")  return "image/x-portable-graymap";// Portable Graymap
    if (fmt =="PPM")  return "image/x-portable-pixmap"; // Portable Pixmap
    if (fmt =="XBM")  return "image/x-xbitmap";         // X11 Bitmap
    if (fmt =="XPM")  return "image/x-xpixmap";         // X11 Pixmap
    if (fmt =="SVG")  return "image/svg+xml";           // Scalable Vector Graphics
    // clang-format on

    return "";
}

/**************************************
 *
 **************************************/
static CoverImage::Format formatStrToFormat(const QByteArray &format)
{
    QByteArray fmt = format.toUpper();
    // clang-format off
    if (fmt =="BMP")  return CoverImage::Format::BMP;   // Windows Bitmap
    if (fmt =="GIF")  return CoverImage::Format::GIF;   // Graphic Interchange Format (optional)
    if (fmt =="JPG")  return CoverImage::Format::JPG;   // Joint Photographic Experts Group
    if (fmt =="JPEG") return CoverImage::Format::JPG;   // Joint Photographic Experts Group
    if (fmt =="PNG")  return CoverImage::Format::PNG;   // Portable Network Graphics
    if (fmt =="PBM")  return CoverImage::Format::PBM;   // Portable Bitmap
    if (fmt =="PGM")  return CoverImage::Format::PGM;   // Portable Graymap
    if (fmt =="PPM")  return CoverImage::Format::PPM;   // Portable Pixmap
    if (fmt =="XBM")  return CoverImage::Format::XBM;   // X11 Bitmap
    if (fmt =="XPM")  return CoverImage::Format::XPM;   // X11 Pixmap
    if (fmt =="SVG")  return CoverImage::Format::SVG;   // Scalable Vector Graphics
    // clang-format on

    return CoverImage::Format::Unknown;
}

/**************************************
 *
 **************************************/
QString CoverImage::fileExt() const
{
    // clang-format off
    switch (mFormat) {
        case Format::Unknown:   return "";
        case Format::BMP:       return "bmp";
        case Format::GIF:       return "gif";
        case Format::JPG:       return "jpeg";
        case Format::PNG:       return "png";
        case Format::PBM:       return "pbm";
        case Format::PGM:       return "pgm";
        case Format::PPM:       return "ppm";
        case Format::XBM:       return "xbm";
        case Format::XPM:       return "xpm";
        case Format::SVG:       return "svg";
    }
    // clang-format on

    return "";
}

/**************************************
 *
 **************************************/
CoverImage::CoverImage(const QString &inFilePath, uint size)
{

    try {
        if (inFilePath.isEmpty()) {
            qCCritical(LOG) << "Input file name is empty";
            throw FlaconError(QObject::tr("file name is empty", "error message text"));
        }

        QImageReader reader(inFilePath);
        QByteArray   format = reader.format();

        mFormat   = formatStrToFormat(format);
        mMimeType = formatToMimeType(format);

        QImage image = reader.read();
        if (image.isNull()) {
            qCCritical(LOG) << "Can't read cover file" << inFilePath << ":" << reader.errorString();
            throw FlaconError(reader.errorString());
        }

        if (size > 0) {
            if (image.width() > int(size) || image.height() > int(size)) {
                image = image.scaled(QSize(size, size), Qt::KeepAspectRatio, Qt::SmoothTransformation);
            }
        }

        mSize  = image.size();
        mDepth = image.depth();

        QBuffer out(&mData);
        out.open(QIODevice::WriteOnly);
        QImageWriter writer(&out, format);
        if (!writer.write(image)) {
            qCCritical(LOG) << "Can't write cover file to memory" << inFilePath << ":" << writer.errorString();
            throw FlaconError(writer.errorString());
        }
    }
    catch (const FlaconError &err) {
        throw FlaconError(QObject::tr(
                                  "I can't read cover image <b>%1</b>:<br>%2",
                                  "%1 - is a file name, %2 - an error text")
                                  .arg(inFilePath, err.what()));
    }
}

/**************************************
 *
 **************************************/
void CoverImage::saveTmpFile(const QString &filePath)
{
    mTmpFilePath = filePath;
    saveAs(mTmpFilePath);
}

/**************************************
 *
 **************************************/
void CoverImage::saveAs(const QString &filePath) const
{
    QFile f(filePath);
    if (!f.open(QFile::WriteOnly)) {
        qCCritical(LOG) << "Can't write cover file to" << filePath << ":" << f.errorString();
        throw FlaconError(QObject::tr("I can't save cover image <b>%1</b>:<br>%2",
                                      "%1 - is file name, %2 - an error text")
                                  .arg(filePath, f.errorString()));
    }
    f.write(mData);
    f.close();
}

/**************************************
 *
 **************************************/
static bool compareCoverImages(const QFileInfo &f1, const QFileInfo &f2, const QString &baseCueFileName)
{
    QStringList preferedNames;
    if (!baseCueFileName.isEmpty()) {
        preferedNames << baseCueFileName;
    }
    preferedNames << "COVER";
    preferedNames << "FRONT";
    preferedNames << "FOLDER";

    QString f1up = f1.completeBaseName().toUpper();
    QString f2up = f2.completeBaseName().toUpper();

    int n1 = 9999;
    int n2 = 9999;

    for (int i = 0; i < preferedNames.count(); ++i) {
        const QString &pattern = preferedNames.at(i).toUpper();

        // complete match ..................
        if (f1up == pattern) {
            n1 = i;
        }

        if (f2up == pattern) {
            n2 = i;
        }

        // filename contains pattern .......
        if (f1up.contains(pattern)) {
            n1 = i + preferedNames.count();
        }

        if (f2up.contains(pattern)) {
            n2 = i + preferedNames.count();
        }
    }

    if (n1 != n2)
        return n1 < n2;

    // If we have 2 files with same name but in different directories,
    // we choose the nearest (with the shorter path).
    int l1 = f1.absoluteFilePath().length();
    int l2 = f2.absoluteFilePath().length();
    if (l1 != l2)
        return l1 < l2;

    return f1.absoluteFilePath() < f2.absoluteFilePath();
}

/**************************************
 *
 **************************************/
QString CoverImage::searchCoverImage(const QDir &startDir, const QString &cueFileName)
{
    QString res;

    for (const QString &file : searchCoverImages(startDir, cueFileName)) {
        QImage img(file);

        if (img.isNull()) {
            continue;
        }

        double ratio = double(img.width()) / double(img.height());

        if (std::abs(1 - ratio) < 0.2) {
            return file;
        }

        if (res.isEmpty()) {
            res = file;
        }
    }

    return res;
}

/**************************************
 *
 **************************************/
QStringList CoverImage::searchCoverImages(const QDir &startDir, const QString &cueFileName)
{
    QString baseCueFileName = QFileInfo(cueFileName).completeBaseName().toUpper();

    QFileInfoList files;

    QStringList exts;
    exts << "*.jpg";
    exts << "*.jpeg";
    exts << "*.png";
    exts << "*.bmp";
    exts << "*.tiff";

    QQueue<QDir> query;
    query << startDir;

    QSet<QString> processed;
    while (!query.isEmpty()) {
        QDir dir(query.dequeue());

        QFileInfoList dirs = dir.entryInfoList(QDir::Dirs | QDir::Readable | QDir::NoDotAndDotDot);
        foreach (QFileInfo d, dirs) {
            if (d.isSymLink())
                d = QFileInfo(d.symLinkTarget());

            if (!processed.contains(d.absoluteFilePath())) {
                processed << d.absoluteFilePath();
                query << d.absoluteFilePath();
            }
        }

        files << dir.entryInfoList(exts, QDir::Files | QDir::Readable);
    }

    std::stable_sort(files.begin(), files.end(), [baseCueFileName](const QFileInfo &a, const QFileInfo &b) {
        return compareCoverImages(a, b, baseCueFileName);
    });

    QStringList res;
    foreach (QFileInfo f, files)
        res << f.absoluteFilePath();

    return res;
}
