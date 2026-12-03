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

bool validQuantity(Quantity value, Quantity minimum)
{
    return value >= minimum && value <= limit;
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
    if (!ok || !validQuantity(quantity))
        return std::nullopt;
    return quantity;
}

TemplateBuilder& TemplateBuilder::quantity(Product product, Quantity quantity)
{
    quantities_[index(product)] = quantity;
    return *this;
}

Result<BasketTemplate> TemplateBuilder::build() const
{
    Quantities recipe{};
    for (const auto product : products) {
        const auto i = index(product);
        if (!quantities_[i] || !validQuantity(*quantities_[i], 1)) {
            return Error{QStringLiteral("%1 por canasta debe ser un entero entre 1 y 1 000 000 000.")
                             .arg(name(product))};
        }
        recipe[i] = *quantities_[i];
    }
    return BasketTemplate(recipe);
}

BasketTemplate standardTemplate()
{
    static const BasketTemplate recipe = [] {
        TemplateBuilder builder;
        for (const auto product : products)
            builder.quantity(product, standardRecipe[index(product)]);
        return std::get<BasketTemplate>(builder.build());
    }();
    return recipe;
}

Evaluation calculate(const Scenario& scenario)
{
    if (scenario.goal && !validQuantity(*scenario.goal))
        return Error{QStringLiteral("La meta debe estar entre 0 y 1 000 000 000.")};

    Quantities capacity{};
    for (const auto product : products) {
        const auto i = index(product);
        if (!validQuantity(scenario.stock[i]))
            return Error{QStringLiteral("Stock fuera de rango para %1.").arg(name(product))};
        capacity[i] = scenario.stock[i] / scenario.recipe.quantity(product);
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
                *scenario.goal * scenario.recipe.quantity(product) - scenario.stock[i]);
        }
    }
    return result;
}

}
