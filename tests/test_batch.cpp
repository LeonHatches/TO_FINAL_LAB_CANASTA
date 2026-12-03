#include "batch.hpp"

#include <QtTest>

using namespace canastas;

class BatchTest : public QObject {
    Q_OBJECT
private slots:
    void equalResultsAndOrder()
    {
        const auto recipe = standardTemplate();
        const std::array scenarios{
            Scenario{{24, 17, 42}, recipe, 20},
            Scenario{{24, 0, 42}, recipe, 20},
            Scenario{{12, 12, 28}, recipe, 14},
            Scenario{{-1, 2, 3}, recipe, 3},
            Scenario{{1, 2, 3}, recipe, {}}
        };
        const SequentialEvaluator sequential;
        const ParallelEvaluator parallel(3);
        const BatchEvaluator& strategy = parallel;
        const auto expected = sequential.evaluate(scenarios);
        QCOMPARE(expected.size(), scenarios.size());
        QCOMPARE(std::get<Calculation>(expected.front()).baskets, 17);
        QVERIFY(std::holds_alternative<Error>(expected[3]));
        for (int repeat = 0; repeat < 10; ++repeat)
            QVERIFY(expected == strategy.evaluate(scenarios));
    }

    void boundarySizes()
    {
        const ParallelEvaluator parallel(12);
        QVERIFY(parallel.evaluate({}).empty());
        const std::array sample{Scenario{{24, 17, 42}, standardTemplate(), 20}};
        QVERIFY(parallel.evaluate(sample) == SequentialEvaluator{}.evaluate(sample));
        QVERIFY(ParallelEvaluator(0).evaluate(sample) == SequentialEvaluator{}.evaluate(sample));
    }
};

QTEST_APPLESS_MAIN(BatchTest)
#include "test_batch.moc"
