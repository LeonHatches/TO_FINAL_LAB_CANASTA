#include "csv_inventory.hpp"

#include <QBuffer>
#include <QtTest>

using namespace canastas;

class CsvTest : public QObject {
    Q_OBJECT
private slots:
    void adaptsReorderedRows()
    {
        QByteArray input = "\xef\xbb\xbfproducto, stock\r\nfideos,42\r\narroz,24\r\naceite,017\r\n";
        QBuffer source(&input);
        QVERIFY(source.open(QIODevice::ReadOnly));
        const auto inventory = CsvInventoryAdapter::read(source);
        QVERIFY(std::holds_alternative<Quantities>(inventory));
        QVERIFY(std::get<Quantities>(inventory) == Quantities({24, 17, 42}));
        const auto result = std::get<Calculation>(calculate({std::get<Quantities>(inventory),
                                                             standardTemplate(), 20}));
        QCOMPARE(result.baskets, 17);
        QVERIFY(result.shortages == Quantities({0, 3, 0}));
    }

    void rejectsInvalidRows_data()
    {
        QTest::addColumn<QByteArray>("csv");
        QTest::addColumn<QString>("expected");
        const QByteArray header("producto,stock\n");
        QTest::newRow("encabezado") << QByteArray("articulo,unidades\n") << QStringLiteral("Encabezado");
        QTest::newRow("duplicado") << (header + "arroz,24\narroz,8\n") << QStringLiteral("duplicado");
        QTest::newRow("faltante") << (header + "arroz,24\naceite,17\n") << QStringLiteral("Fideos");
        QTest::newRow("desconocido") << (header + "papa,4\n") << QStringLiteral("arroz, aceite o fideos");
        QTest::newRow("columnas") << (header + "aceite,2,3\n") << QStringLiteral("dos columnas");
        QTest::newRow("decimal") << (header + "arroz,2.5\n") << QStringLiteral("rango");
        QTest::newRow("negativo") << (header + "fideos,-1\n") << QStringLiteral("rango");
        QTest::newRow("limite") << (header + "arroz,1000000001\n") << QStringLiteral("rango");
        QTest::newRow("codificacion") << (header + "\xff") << QStringLiteral("UTF-8");
        QTest::newRow("truncado") << (header + "\xc3") << QStringLiteral("UTF-8");
        QTest::newRow("tamano") << QByteArray(4097, 'x') << QStringLiteral("4096");
    }

    void rejectsInvalidRows()
    {
        QFETCH(QByteArray, csv);
        QFETCH(QString, expected);
        QBuffer source(&csv);
        QVERIFY(source.open(QIODevice::ReadOnly));
        const auto inventory = CsvInventoryAdapter::read(source);
        QVERIFY(std::holds_alternative<Error>(inventory));
        QVERIFY2(std::get<Error>(inventory).message.contains(expected),
                 qPrintable(std::get<Error>(inventory).message));
    }

    void rejectsClosedSource()
    {
        QBuffer source;
        QVERIFY(std::holds_alternative<Error>(CsvInventoryAdapter::read(source)));
    }
};

QTEST_APPLESS_MAIN(CsvTest)
#include "test_csv.moc"
