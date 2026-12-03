#include "batch.hpp"

#include <QCoreApplication>
#include <QSaveFile>
#include <QTextStream>
#include <algorithm>
#include <chrono>
#include <thread>

namespace {

using namespace canastas;
using Clock = std::chrono::steady_clock;
using Nanoseconds = std::chrono::nanoseconds;
constexpr int repetitions = 15;

struct Sample {
    std::vector<Evaluation> results;
    Nanoseconds elapsed;
};

Sample run(const BatchEvaluator& evaluator, std::span<const Scenario> scenarios)
{
    const auto start = Clock::now();
    auto results = evaluator.evaluate(scenarios);
    return {std::move(results), std::chrono::duration_cast<Nanoseconds>(Clock::now() - start)};
}

auto generate(Quantity size)
{
    std::vector<Scenario> scenarios;
    scenarios.reserve(size);
    const auto recipe = standardTemplate();
    for (Quantity i = 0; i < size; ++i) {
        const auto goal = i % 5 == 0 ? std::optional<Quantity>{} : std::optional<Quantity>{i % 125};
        scenarios.push_back({{(i * 11) % 257, (i * 17) % 239, (i * 29) % 467}, recipe, goal});
    }
    return scenarios;
}

template<class Times>
auto median(Times times)
{
    std::ranges::sort(times);
    return times[times.size() / 2];
}

bool measure(QTextStream& raw, QTextStream& summary, unsigned workers)
{
    const SequentialEvaluator sequential;
    const ParallelEvaluator parallel(workers);
    raw << "escenarios,repeticion,orden,hilos,secuencial_ns,paralela_ns,equivalentes\n";
    summary << "escenarios,repeticiones,hilos,mediana_secuencial_ns,mediana_paralela_ns,razon_sec_par,equivalentes\n";
    summary.setRealNumberNotation(QTextStream::FixedNotation);
    summary.setRealNumberPrecision(4);

    for (const Quantity size : {16, 4096, 131072}) {
        const auto scenarios = generate(size);
        if (sequential.evaluate(scenarios) != parallel.evaluate(scenarios))
            return false;
        std::array<qint64, repetitions> seqTimes{}, parTimes{};
        for (int i = 0; i < repetitions; ++i) {
            Sample seq, par;
            const bool sequenceFirst = i % 2 == 0;
            if (sequenceFirst) {
                seq = run(sequential, scenarios);
                par = run(parallel, scenarios);
            } else {
                par = run(parallel, scenarios);
                seq = run(sequential, scenarios);
            }
            if (seq.results != par.results)
                return false;
            seqTimes[i] = seq.elapsed.count();
            parTimes[i] = par.elapsed.count();
            raw << size << ',' << i + 1 << ',' << (sequenceFirst ? "SP" : "PS")
                << ',' << workers << ',' << seqTimes[i] << ',' << parTimes[i] << ",1\n";
        }

        const auto seq = median(seqTimes);
        const auto par = median(parTimes);
        const auto speedup = static_cast<double>(seq) / static_cast<double>(par);
        summary << size << ',' << repetitions << ',' << workers << ','
                << seq << ',' << par << ',' << speedup << ",1\n";
        QTextStream(stdout) << size << " escenarios | mediana sec. " << seq
                            << " ns | mediana par. " << par << " ns | equivalentes\n";
    }
    return true;
}

}

int main(int argc, char* argv[])
{
    const QCoreApplication application(argc, argv);
    const auto args = application.arguments();
    if (args.size() != 3) {
        QTextStream(stderr) << "Uso: canastas_bench muestras.csv resumen.csv\n";
        return 2;
    }
    QSaveFile rawFile(args[1]), summaryFile(args[2]);
    if (!rawFile.open(QIODevice::WriteOnly) || !summaryFile.open(QIODevice::WriteOnly)) {
        QTextStream(stderr) << "No se pudieron abrir los CSV de salida.\n";
        return 2;
    }

    QTextStream raw(&rawFile), summary(&summaryFile);
    const auto workers = std::clamp(std::thread::hardware_concurrency(), 1U, 4U);
    if (!measure(raw, summary, workers)) {
        QTextStream(stderr) << "Las estrategias produjeron resultados diferentes.\n";
        return 1;
    }
    raw.flush();
    summary.flush();
    if (!rawFile.commit() || !summaryFile.commit()) {
        QTextStream(stderr) << "No se pudieron guardar los CSV de salida.\n";
        return 2;
    }
    return 0;
}
