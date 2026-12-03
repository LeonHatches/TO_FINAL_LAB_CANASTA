#include "controller.hpp"
#include "window.hpp"

#include <QLineEdit>
#include <QPushButton>

namespace canastas {

Controller::Controller(Window& window) : window_(window)
{
    connect(&window.calculateButton(), &QPushButton::clicked, this, &Controller::evaluate);
    for (const auto product : products) {
        for (auto* field : {&window.stock(product), &window.recipe(product)}) {
            connect(field, &QLineEdit::returnPressed, this, &Controller::evaluate);
            connect(field, &QLineEdit::textChanged, &window, &Window::clearResult);
        }
    }
    connect(&window.goal(), &QLineEdit::returnPressed, this, &Controller::evaluate);
    connect(&window.goal(), &QLineEdit::textChanged, &window, &Window::clearResult);
}

void Controller::evaluate()
{
    const auto read = [this](QLineEdit& field, Quantity minimum) -> std::optional<Quantity> {
        const auto value = parseQuantity(field.text());
        if (!value || *value < minimum) {
            window_.showError(QStringLiteral("%1: ingrese un entero entre %2 y 1 000 000 000.")
                                  .arg(field.accessibleName()).arg(minimum));
            field.setFocus();
            field.selectAll();
            return std::nullopt;
        }
        return value;
    };

    Scenario scenario{};
    for (const auto product : products) {
        const auto stock = read(window_.stock(product), 0);
        if (!stock)
            return;
        const auto recipe = read(window_.recipe(product), 1);
        if (!recipe)
            return;
        scenario.stock[index(product)] = *stock;
        scenario.recipe[index(product)] = *recipe;
    }
    if (!window_.goal().text().trimmed().isEmpty()) {
        scenario.goal = read(window_.goal(), 0);
        if (!scenario.goal)
            return;
    }

    const auto evaluation = calculate(scenario);
    if (const auto* result = std::get_if<Calculation>(&evaluation))
        window_.showResult(*result);
    else
        window_.showError(std::get<QString>(evaluation));
}

}
