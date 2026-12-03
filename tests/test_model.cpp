#include "model.hpp"

#include <QtTest>

using namespace canastas;

class ModelTest : public QObject {
    Q_OBJECT
private slots:
    void demo()
    {
        const auto result = std::get<Calculation>(calculate({{24, 17, 42}, standardRecipe, 20}));
        QCOMPARE(result.baskets, 17);
        QVERIFY(result.limiting == std::vector{Product::Oil});
        QVERIFY(result.shortages == Quantities({0, 3, 0}));
    }

    void zeroAndTie()
    {
        const auto zero = std::get<Calculation>(calculate({{24, 0, 42}, standardRecipe, 20}));
        QCOMPARE(zero.baskets, 0);
        QVERIFY(zero.limiting == std::vector{Product::Oil});
        QVERIFY(zero.shortages == Quantities({0, 20, 0}));

        const auto tie = std::get<Calculation>(calculate({{12, 12, 28}, standardRecipe, 14}));
        QCOMPARE(tie.baskets, 12);
        QVERIFY((tie.limiting == std::vector{Product::Rice, Product::Oil}));
        QVERIFY(tie.shortages == Quantities({2, 2, 0}));
    }

    void goalStates()
    {
        const auto covered = std::get<Calculation>(calculate({{24, 17, 42}, standardRecipe, 12}));
        QVERIFY(covered.shortages == Quantities({0, 0, 0}));
        const auto absent = std::get<Calculation>(calculate({{24, 17, 42}, standardRecipe, {}}));
        QVERIFY(!absent.shortages);
        const auto zero = std::get<Calculation>(calculate({{0, 0, 0}, standardRecipe, 0}));
        QVERIFY(zero.shortages == Quantities({0, 0, 0}));
        QCOMPARE(zero.limiting.size(), products.size());
    }

    void invalidAndBounds()
    {
        QVERIFY(std::holds_alternative<QString>(calculate({{-1, 2, 3}, standardRecipe, {}})));
        QVERIFY(std::holds_alternative<QString>(calculate({{1, 2, 3}, {1, 0, 2}, {}})));
        QVERIFY(std::holds_alternative<QString>(calculate({{1, 2, 3}, standardRecipe, limit + 1})));
        QVERIFY(std::holds_alternative<QString>(calculate({{limit + 1, 2, 3}, standardRecipe, {}})));
        QVERIFY(!parseQuantity(QStringLiteral("1.2")));
        QVERIFY(!parseQuantity(QStringLiteral("-1")));
        QVERIFY(!parseQuantity(QStringLiteral("1000000001")));
        QCOMPARE(parseQuantity(QStringLiteral(" 0001 ")).value(), 1);

        const auto big = std::get<Calculation>(calculate({{0, 0, 0}, {limit, 1, 1}, limit}));
        QCOMPARE(big.shortages->at(0), 1'000'000'000'000'000'000LL);
    }
};

QTEST_APPLESS_MAIN(ModelTest)
#include "test_model.moc"
