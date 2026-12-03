#include "batch.hpp"

#include <algorithm>
#include <future>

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

ParallelEvaluator::ParallelEvaluator(std::size_t workers) : workers_(std::max(std::size_t{1}, workers))
{}

std::vector<Evaluation> ParallelEvaluator::evaluate(std::span<const Scenario> scenarios) const
{
    std::vector<Evaluation> results(scenarios.size());
    const auto count = std::min(workers_, scenarios.size());
    std::vector<std::future<void>> tasks;
    tasks.reserve(count);
    std::size_t offset = 0;
    for (std::size_t i = 0; i < count; ++i) {
        const auto size = scenarios.size() / count + (i < scenarios.size() % count ? 1 : 0);
        const auto input = scenarios.subspan(offset, size);
        const auto output = std::span(results).subspan(offset, size);
        // Los intervalos son disjuntos y el vector conserva su tamaño hasta la unión.
        tasks.push_back(std::async(std::launch::async, [input, output] {
            evaluateRange(input, output);
        }));
        offset += size;
    }
    for (auto& task : tasks)
        task.get();
    return results;
}

}
