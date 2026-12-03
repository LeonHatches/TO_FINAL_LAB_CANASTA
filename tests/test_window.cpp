#include "controller.hpp"
#include "window.hpp"

#include <QDir>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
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
};

QTEST_MAIN(WindowTest)
#include "test_window.moc"
