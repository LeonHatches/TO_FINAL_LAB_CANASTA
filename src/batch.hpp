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
    explicit ParallelEvaluator(int workers);
    std::vector<Evaluation> evaluate(std::span<const Scenario> scenarios) const override;

private:
    int workers_;
};

}
