#pragma once

#include <QString>
#include <array>
#include <cstdint>
#include <optional>
#include <variant>
#include <vector>

namespace canastas {

using Quantity = std::int64_t;
inline constexpr Quantity limit = 1'000'000'000;
enum class Product { Rice, Oil, Pasta };
inline constexpr std::array products{Product::Rice, Product::Oil, Product::Pasta};
using Quantities = std::array<Quantity, products.size()>;
inline constexpr Quantities standardRecipe{1, 1, 2};

constexpr std::size_t index(Product product) { return static_cast<std::size_t>(product); }
QString name(Product product);
QString unit(Product product);

struct Scenario {
    Quantities stock;
    Quantities recipe;
    std::optional<Quantity> goal;
};

struct Calculation {
    Quantity baskets;
    std::vector<Product> limiting;
    std::optional<Quantities> shortages;

    bool operator==(const Calculation&) const = default;
};

using Evaluation = std::variant<Calculation, QString>;
std::optional<Quantity> parseQuantity(const QString& text);
Evaluation calculate(const Scenario& scenario);

}
