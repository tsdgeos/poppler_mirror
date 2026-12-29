#include <QtCore/QDir>
#include <QtCore/QFile>
#include <QtCore/QTemporaryDir>
#include <QtTest/QTest>

#include <poppler-qt5.h>

#include <memory>

class TestDataDir : public QObject
{
    Q_OBJECT
public:
    explicit TestDataDir(QObject *parent = nullptr) : QObject(parent) { }
private Q_SLOTS:
    static void testDataDirLifetime();
    static void testDataDirEncodingData();
};

void TestDataDir::testDataDirLifetime()
{
    QTemporaryDir directory;
    QVERIFY(directory.isValid());
    QVERIFY(Poppler::setDataDir(directory.path()));
    {
        std::unique_ptr<Poppler::Document> document(Poppler::Document::load(QStringLiteral(TESTDATADIR "/unittestcases/cjk-datadir.pdf")));
        QVERIFY(document);
        QVERIFY(!Poppler::setDataDir(QString()));
    }
    QVERIFY(Poppler::setDataDir(QString()));
}

void TestDataDir::testDataDirEncodingData()
{
    QTemporaryDir directory;
    QVERIFY(directory.isValid());
    const QStringList sentences = {
        QStringLiteral("人生得意须尽欢，莫使金樽空对月。"),
        QStringLiteral("人生得意須盡歡，莫使金樽空對月。"),
        QStringLiteral("人生の喜びを存分に楽しみ、黄金の杯を空のまま月に向けてはならない。"),
        QStringLiteral("인생의 기쁨을 마음껏 누리고, 황금 술잔을 빈 채로 달을 향하게 하지 마라."),
    };
    const QStringList collections = { QStringLiteral("Adobe-GB1"), QStringLiteral("Adobe-CNS1"), QStringLiteral("Adobe-Japan1"), QStringLiteral("Adobe-Korea1") };
    const QString dataDir = directory.path() + QStringLiteral("/映射");
    QVERIFY(QDir().mkpath(dataDir + QStringLiteral("/cidToUnicode")));
    for (int i = 0; i < sentences.size(); ++i) {
        QByteArray data("0000\n");
        for (const QChar character : sentences[i]) {
            data += QByteArray::number(character.unicode(), 16) + '\n';
        }
        QFile mapping(dataDir + QStringLiteral("/cidToUnicode/") + collections[i]);
        QVERIFY(mapping.open(QIODevice::WriteOnly));
        QCOMPARE(mapping.write(data), qint64(data.size()));
    }

    QVERIFY(Poppler::setDataDir(dataDir));
    {
        std::unique_ptr<Poppler::Document> document(Poppler::Document::load(QStringLiteral(TESTDATADIR "/unittestcases/cjk-datadir.pdf")));
        QVERIFY(document);
        std::unique_ptr<Poppler::Page> page(document->page(0));
        QVERIFY(page);
        const QStringList lines = page->text(QRectF()).trimmed().split(QChar(0x0a), Qt::SkipEmptyParts);
        QCOMPARE(lines.size(), sentences.size());
        for (int i = 0; i < sentences.size(); ++i) {
            QCOMPARE(lines[i].simplified(), sentences[i]);
        }
    }
    QVERIFY(Poppler::setDataDir(QString()));
}

QTEST_GUILESS_MAIN(TestDataDir)
#include "check_datadir.moc"
