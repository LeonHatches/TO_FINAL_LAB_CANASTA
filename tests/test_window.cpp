#include "controller.hpp"
#include "window.hpp"

#include <QDir>
#include <QFile>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QTemporaryDir>
#include <QtTest>

using namespace canastas;

class WindowTest : public QObject {
    Q_OBJECT
private slots:
    void walkthrough()
    {
        Window window;
        const Controller controller(window);
        window.show();
        QVERIFY(QTest::qWaitForWindowExposed(&window));

        const auto folder = qEnvironmentVariable("CANASTAS_CAPTURAS");
        const auto capture = [&](const QString& file) {
            if (!folder.isEmpty()) {
                QVERIFY(QDir().mkpath(folder));
                QCoreApplication::processEvents();
                QVERIFY(window.grab().save(QDir(folder).filePath(file)));
            }
        };

        capture(QStringLiteral("inicial.png"));
        QTest::keyClicks(&window.stock(Product::Rice), "24");
        QTest::keyClicks(&window.stock(Product::Oil), "17");
        QTest::keyClicks(&window.stock(Product::Pasta), "42");
        QTest::keyClicks(&window.goal(), "20");
        QTest::mouseClick(&window.calculateButton(), Qt::LeftButton);
        QCOMPARE(window.findChild<QLabel*>("capacity")->text(), QStringLiteral("17"));
        QVERIFY(window.findChild<QLabel*>("limiting")->text().contains(QStringLiteral("Aceite")));
        QVERIFY(window.findChild<QLabel*>("shortages")->text().contains(QStringLiteral("Aceite: 3 botella(s)")));
        capture(QStringLiteral("calculo.png"));

        window.stock(Product::Oil).setText(QStringLiteral("0"));
        QTest::mouseClick(&window.calculateButton(), Qt::LeftButton);
        QCOMPARE(window.findChild<QLabel*>("capacity")->text(), QStringLiteral("0"));
        capture(QStringLiteral("stock-cero.png"));

        window.stock(Product::Oil).setText(QStringLiteral("-1"));
        QTest::mouseClick(&window.calculateButton(), Qt::LeftButton);
        QCOMPARE(window.findChild<QLabel*>("capacity")->text(), QStringLiteral("—"));
        QVERIFY(window.findChild<QLabel*>("message")->isVisible());
        capture(QStringLiteral("validacion.png"));
    }

    void importsAndRecovers()
    {
        Window window;
        Controller controller(window);
        window.show();
        QVERIFY(QTest::qWaitForWindowExposed(&window));

        QTemporaryDir directory;
        QVERIFY(directory.isValid());
        QFile valid(directory.filePath(QStringLiteral("valido.csv")));
        QVERIFY(valid.open(QIODevice::WriteOnly));
        const QByteArray contents("producto,stock\nfideos,42\narroz,24\naceite,17\n");
        QCOMPARE(valid.write(contents), contents.size());
        valid.close();

        window.goal().setText(QStringLiteral("20"));
        window.recipe(Product::Rice).setText(QStringLiteral("2"));
        controller.importInventory(valid.fileName());
        QCOMPARE(window.stock(Product::Rice).text(), QStringLiteral("24"));
        QCOMPARE(window.stock(Product::Oil).text(), QStringLiteral("17"));
        QCOMPARE(window.stock(Product::Pasta).text(), QStringLiteral("42"));
        QCOMPARE(window.recipe(Product::Rice).text(), QStringLiteral("2"));
        QCOMPARE(window.goal().text(), QStringLiteral("20"));
        QVERIFY(window.findChild<QLabel*>("limiting")->text().contains(QStringLiteral("Inventario cargado")));

        const auto folder = qEnvironmentVariable("CANASTAS_CAPTURAS");
        if (!folder.isEmpty()) {
            QCoreApplication::processEvents();
            QVERIFY(window.grab().save(QDir(folder).filePath(QStringLiteral("inventario-importado.png"))));
        }

        window.recipe(Product::Rice).setText(QStringLiteral("1"));
        QTest::mouseClick(&window.calculateButton(), Qt::LeftButton);
        QCOMPARE(window.findChild<QLabel*>("capacity")->text(), QStringLiteral("17"));
        QVERIFY(window.findChild<QLabel*>("shortages")->text().indexOf(QStringLiteral("Aceite: 3")) <
                window.findChild<QLabel*>("shortages")->text().indexOf(QStringLiteral("Arroz: 0")));

        QFile invalid(directory.filePath(QStringLiteral("duplicado.csv")));
        QVERIFY(invalid.open(QIODevice::WriteOnly));
        const QByteArray duplicate("producto,stock\narroz,99\naceite,51\narroz,1\n");
        QCOMPARE(invalid.write(duplicate), duplicate.size());
        invalid.close();

        controller.importInventory(invalid.fileName());
        QCOMPARE(window.findChild<QLabel*>("capacity")->text(), QStringLiteral("—"));
        QVERIFY(window.findChild<QLabel*>("message")->text().contains(QStringLiteral("duplicado")));
        QCOMPARE(window.stock(Product::Rice).text(), QStringLiteral("24"));
        QCOMPARE(window.stock(Product::Oil).text(), QStringLiteral("17"));
        QCOMPARE(window.stock(Product::Pasta).text(), QStringLiteral("42"));
        QCOMPARE(window.goal().text(), QStringLiteral("20"));
        if (!folder.isEmpty()) {
            QCoreApplication::processEvents();
            QVERIFY(window.grab().save(QDir(folder).filePath(QStringLiteral("csv-rechazado.png"))));
        }

        controller.importInventory(directory.filePath(QStringLiteral("ausente.csv")));
        QVERIFY(window.findChild<QLabel*>("message")->text().contains(QStringLiteral("No se pudo abrir")));
        QCOMPARE(window.stock(Product::Oil).text(), QStringLiteral("17"));

        QTest::mouseClick(&window.calculateButton(), Qt::LeftButton);
        QCOMPARE(window.findChild<QLabel*>("capacity")->text(), QStringLiteral("17"));
        QVERIFY(!window.findChild<QLabel*>("message")->isVisible());
    }
};

QTEST_MAIN(WindowTest)
#include "test_window.moc"
