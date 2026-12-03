#include "batch.hpp"

#include <QThreadPool>
#include <QtConcurrentRun>
#include <algorithm>

namespace canastas {
namespace {

void evaluateRange(std::span<const Scenario> input, std::span<Evaluation> output)
{
    std::ranges::transform(input, output.begin(), calculate);
}

}

std::vector<Evaluation> SequentialEvaluator::evaluate(std::span<const Scenario> scenarios) const
{
    std::vector<Evaluation> results(scenarios.size());
    evaluateRange(scenarios, results);
    return results;
}

ParallelEvaluator::ParallelEvaluator(int workers) : workers_(std::max(1, workers))
{}

std::vector<Evaluation> ParallelEvaluator::evaluate(std::span<const Scenario> scenarios) const
{
    std::vector<Evaluation> results(scenarios.size());
    const auto count = std::min(static_cast<std::size_t>(workers_), scenarios.size());
    if (count == 0)
        return results;

    QThreadPool pool;
    pool.setMaxThreadCount(static_cast<int>(count));
    std::vector<QFuture<void>> tasks;
    tasks.reserve(count);
    std::size_t offset = 0;
    for (std::size_t i = 0; i < count; ++i) {
        const auto size = scenarios.size() / count + (i < scenarios.size() % count ? 1 : 0);
        const auto input = scenarios.subspan(offset, size);
        const auto output = std::span(results).subspan(offset, size);
        // Los intervalos son disjuntos y el vector conserva su tamaño hasta la unión.
        tasks.push_back(QtConcurrent::run(&pool, [input, output] {
            evaluateRange(input, output);
        }));
        offset += size;
    }
    for (auto& task : tasks)
        task.waitForFinished();
    return results;
}

}
