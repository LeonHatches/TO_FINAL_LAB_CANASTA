#pragma once

#include "model.hpp"

#include <span>

namespace canastas {

class BatchEvaluator {
public:
    virtual ~BatchEvaluator() = default;
    virtual std::vector<Evaluation> evaluate(std::span<const Scenario> scenarios) const = 0;
};

class SequentialEvaluator final : public BatchEvaluator {
public:
    std::vector<Evaluation> evaluate(std::span<const Scenario> scenarios) const override;
};

class ParallelEvaluator final : public BatchEvaluator {
public:
    explicit ParallelEvaluator(std::size_t workers);
    std::vector<Evaluation> evaluate(std::span<const Scenario> scenarios) const override;

private:
    std::size_t workers_;
};

}
