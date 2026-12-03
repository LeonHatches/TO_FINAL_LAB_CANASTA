#include "model.hpp"

#include <algorithm>

namespace canastas {

QString name(Product product)
{
    static const std::array labels{QStringLiteral("Arroz"), QStringLiteral("Aceite"),
                                   QStringLiteral("Fideos")};
    return labels.at(index(product));
}

QString unit(Product product)
{
    static const std::array labels{QStringLiteral("bolsa(s)"), QStringLiteral("botella(s)"),
                                   QStringLiteral("paquete(s)")};
    return labels.at(index(product));
}

std::optional<Quantity> parseQuantity(const QString& text)
{
    const auto value = text.trimmed();
    if (value.isEmpty() || !std::ranges::all_of(value, [](QChar digit) {
            return digit >= u'0' && digit <= u'9';
        })) {
        return std::nullopt;
    }
    bool ok = false;
    const auto quantity = value.toLongLong(&ok);
    if (!ok || quantity > limit)
        return std::nullopt;
    return quantity;
}

Evaluation calculate(const Scenario& scenario)
{
    if (scenario.goal && (*scenario.goal < 0 || *scenario.goal > limit))
        return QStringLiteral("La meta debe estar entre 0 y 1 000 000 000.");

    Quantities capacity{};
    for (const auto product : products) {
        const auto i = index(product);
        if (scenario.stock[i] < 0 || scenario.stock[i] > limit)
            return QStringLiteral("Stock fuera de rango para %1.").arg(name(product));
        if (scenario.recipe[i] < 1 || scenario.recipe[i] > limit)
            return QStringLiteral("Use al menos una unidad de %1 por canasta.").arg(name(product));
        capacity[i] = scenario.stock[i] / scenario.recipe[i];
    }

    Calculation result{std::ranges::min(capacity), {}, std::nullopt};
    if (scenario.goal)
        result.shortages.emplace();
    for (const auto product : products) {
        const auto i = index(product);
        if (capacity[i] == result.baskets)
            result.limiting.push_back(product);
        if (result.shortages) {
            // Los operandos están acotados y su producto cabe en 64 bits.
            (*result.shortages)[i] = std::max(Quantity{0},
                *scenario.goal * scenario.recipe[i] - scenario.stock[i]);
        }
    }
    return result;
}

}
