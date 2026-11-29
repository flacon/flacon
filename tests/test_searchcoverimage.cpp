/* BEGIN_COMMON_COPYRIGHT_HEADER
 * (c)LGPL2+
 *
 * Flacon - audio File Encoder
 * https://github.com/flacon/flacon
 *
 * Copyright: 2017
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

#include "flacontest.h"
#include "tools.h"
#include <QTest>
#include <QStringList>
#include <QFileInfo>
#include <QFile>
#include <QDir>
#include <QImage>
#include "coverimage.h"

struct TestSearchCoverImage_Case
{
    QStringList imgFiles;
    QString     expected;
    QString     cueFileName;

    void clear()
    {
        imgFiles.clear();
        expected.clear();
    }
};
Q_DECLARE_METATYPE(TestSearchCoverImage_Case)

/************************************************
 *
 ************************************************/
void TestFlacon::testSearchCoverImage()
{
    QFETCH(TestSearchCoverImage_Case, test);

    foreach (QString f, test.imgFiles) {
        QFileInfo(dir() + "/" + f).dir().mkpath(".");
        QImage img(QSize(1, 1), QImage::Format_RGB32);
        img.save(dir() + "/" + f);
    }

    QString result = CoverImage::searchCoverImage(dir(), test.cueFileName);
    QString expected;
    if (!test.expected.isEmpty())
        expected = QFileInfo(dir() + "/" + test.expected).absoluteFilePath();

    QCOMPARE(result, expected);
}

/************************************************
 *
 ************************************************/
void TestFlacon::testSearchCoverImage_data()
{
    QTest::addColumn<TestSearchCoverImage_Case>("test", nullptr);
    TestSearchCoverImage_Case req;

    // .....................................
    req.clear();
    req.expected = "";

    QTest::newRow("01") << req;

    // .....................................
    req.clear();
    req.imgFiles
            << "cover.jpg";
    req.expected = "cover.jpg";

    QTest::newRow("02") << req;

    // .....................................
    req.clear();
    req.imgFiles
            << "Cover.jpg";
    req.expected = "Cover.jpg";

    QTest::newRow("03") << req;

    // .....................................
    req.clear();
    req.imgFiles
            << "Covers/Cover.jpg";
    req.expected = "Covers/Cover.jpg";

    QTest::newRow("04") << req;

    // .....................................
    req.clear();
    req.imgFiles
            << "AAA.jpg"
            << "Cover.jpg";
    req.expected = "Cover.jpg";

    QTest::newRow("05") << req;

    // .....................................
    req.clear();
    req.imgFiles
            << "CoVeR.Jpg"
            << "Folder.png";
    req.expected = "CoVeR.Jpg";

    QTest::newRow("06") << req;

    // .....................................
    req.clear();
    req.imgFiles
            << "Covers/folder.jpg"
            << "Covers/Back.jpg"
            << "Covers/Front_inside.jpg"
            << "Covers/Matrix.jpg"
            << "Covers/CD.jpg"
            << "Covers/Front.jpg"
            << "Front.JPG";
    req.expected = "Front.JPG";

    QTest::newRow("07") << req;

    // .....................................
    req.clear();
    req.imgFiles
            << "Art/01 front.jpg"
            << "Art/02 back.jpg	03"
            << "Art/disc.jpg"
            << "Art/04 matrix.jpg"
            << "Art/booklet01.jpg"
            << "Art/booklet02.jpg"
            << "Art/booklet03.jpg"
            << "Art/booklet04.jpg"
            << "Art/booklet05.jpg"
            << "Art/booklet06.jpg";
    req.expected = "Art/01 front.jpg";

    QTest::newRow("08 Art/01 front.jpg") << req;

    // .....................................
    req.clear();
    req.cueFileName = "The King's Singers [with The Gordon Langford Trio].cue";
    req.imgFiles
            << "1971 - The King's Singers [with The Gordon Langford Trio].jpg"
            << "1986 - The Beatles Connection.jpg"
            << "2003 - Christmas.jpg"
            << "2010 - Bach - Christmas Oratorio [with WDR Band, arr. and cond. by Bill Dobbins] CD01.jpg"
            << "2010 - Bach - Christmas Oratorio [with WDR Band, arr. and cond. by Bill Dobbins] CD02.jpg"
            << "2013 - Let It Snow [with oboe Albrecht Mayer].jpg";

    req.expected = "1971 - The King's Singers [with The Gordon Langford Trio].jpg";
    QTest::newRow("09 Issue 264 [1]") << req;

    // .....................................
    req.clear();
    req.cueFileName = "1986 - The Beatles Connection.cue";
    req.imgFiles
            << "1971 - The King's Singers [with The Gordon Langford Trio].jpg"
            << "1986 - The Beatles Connection.jpg"
            << "2003 - Christmas.jpg"
            << "2010 - Bach - Christmas Oratorio [with WDR Band, arr. and cond. by Bill Dobbins] CD01.jpg"
            << "2010 - Bach - Christmas Oratorio [with WDR Band, arr. and cond. by Bill Dobbins] CD02.jpg"
            << "2013 - Let It Snow [with oboe Albrecht Mayer].jpg";

    req.expected = "1986 - The Beatles Connection.jpg";
    QTest::newRow("09 Issue 264 [2]") << req;

    // .....................................
    req.clear();
    req.cueFileName = "2003 - Christmas.cue";
    req.imgFiles
            << "1971 - The King's Singers [with The Gordon Langford Trio].jpg"
            << "1986 - The Beatles Connection.jpg"
            << "2003 - Christmas.jpg"
            << "2010 - Bach - Christmas Oratorio [with WDR Band, arr. and cond. by Bill Dobbins] CD01.jpg"
            << "2010 - Bach - Christmas Oratorio [with WDR Band, arr. and cond. by Bill Dobbins] CD02.jpg"
            << "2013 - Let It Snow [with oboe Albrecht Mayer].jpg";

    req.expected = "2003 - Christmas.jpg";
    QTest::newRow("09 Issue 264 [3]") << req;

    // .....................................
    req.clear();
    req.cueFileName = "2010 - Bach - Christmas Oratorio [with WDR Band, arr. and cond. by Bill Dobbins] CD01.cue";
    req.imgFiles
            << "1971 - The King's Singers [with The Gordon Langford Trio].jpg"
            << "1986 - The Beatles Connection.jpg"
            << "2003 - Christmas.jpg"
            << "2010 - Bach - Christmas Oratorio [with WDR Band, arr. and cond. by Bill Dobbins] CD01.jpg"
            << "2010 - Bach - Christmas Oratorio [with WDR Band, arr. and cond. by Bill Dobbins] CD02.jpg"
            << "2013 - Let It Snow [with oboe Albrecht Mayer].jpg";

    req.expected = "2010 - Bach - Christmas Oratorio [with WDR Band, arr. and cond. by Bill Dobbins] CD01.jpg";
    QTest::newRow("09 Issue 264 [4]") << req;

    // .....................................
    req.clear();
    req.cueFileName = "2010 - Bach - Christmas Oratorio [with WDR Band, arr. and cond. by Bill Dobbins] CD02.cue";
    req.imgFiles
            << "1971 - The King's Singers [with The Gordon Langford Trio].jpg"
            << "1986 - The Beatles Connection.jpg"
            << "2003 - Christmas.jpg"
            << "2010 - Bach - Christmas Oratorio [with WDR Band, arr. and cond. by Bill Dobbins] CD01.jpg"
            << "2010 - Bach - Christmas Oratorio [with WDR Band, arr. and cond. by Bill Dobbins] CD02.jpg"
            << "2013 - Let It Snow [with oboe Albrecht Mayer].jpg";

    req.expected = "2010 - Bach - Christmas Oratorio [with WDR Band, arr. and cond. by Bill Dobbins] CD02.jpg";
    QTest::newRow("09 Issue 264 [5]") << req;

    // .....................................
    req.clear();
    req.cueFileName = "2013 - Let It Snow [with oboe Albrecht Mayer].cue";
    req.imgFiles
            << "1971 - The King's Singers [with The Gordon Langford Trio].jpg"
            << "1986 - The Beatles Connection.jpg"
            << "2003 - Christmas.jpg"
            << "2010 - Bach - Christmas Oratorio [with WDR Band, arr. and cond. by Bill Dobbins] CD01.jpg"
            << "2010 - Bach - Christmas Oratorio [with WDR Band, arr. and cond. by Bill Dobbins] CD02.jpg"
            << "2013 - Let It Snow [with oboe Albrecht Mayer].jpg";

    req.expected = "2013 - Let It Snow [with oboe Albrecht Mayer].jpg";
    QTest::newRow("09 Issue 264 [6]") << req;
}
