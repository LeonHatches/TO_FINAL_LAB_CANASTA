#include "controller.hpp"
#include "csv_inventory.hpp"
#include "window.hpp"

#include <QFile>
#include <QFileDialog>
#include <QLineEdit>
#include <QPushButton>

namespace canastas {

Controller::Controller(Window& window) : window_(window)
{
    connect(&window.calculateButton(), &QPushButton::clicked, this, &Controller::evaluate);
    connect(&window.importButton(), &QPushButton::clicked, this, [this] {
        const auto file = QFileDialog::getOpenFileName(&window_, QStringLiteral("Cargar inventario CSV"),
                                                      {}, QStringLiteral("Inventario CSV (*.csv)"));
        if (!file.isEmpty())
            importInventory(file);
    });
    for (const auto product : products) {
        for (auto* field : {&window.stock(product), &window.recipe(product)}) {
            connect(field, &QLineEdit::returnPressed, this, &Controller::evaluate);
            connect(field, &QLineEdit::textChanged, &window, &Window::clearResult);
        }
    }
    connect(&window.goal(), &QLineEdit::returnPressed, this, &Controller::evaluate);
    connect(&window.goal(), &QLineEdit::textChanged, &window, &Window::clearResult);
}

void Controller::importInventory(const QString& path)
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly)) {
        window_.showError(QStringLiteral("No se pudo abrir el inventario CSV. %1").arg(file.errorString()));
        return;
    }
    const auto result = CsvInventoryAdapter::read(file);
    if (const auto* error = std::get_if<Error>(&result)) {
        window_.showError(error->message);
        return;
    }
    window_.showImported(std::get<Quantities>(result));
}

void Controller::evaluate()
{
    const auto read = [this](QLineEdit& field, Quantity minimum) -> std::optional<Quantity> {
        const auto value = parseQuantity(field.text());
        if (!value || !validQuantity(*value, minimum)) {
            window_.showError(QStringLiteral("%1: ingrese un entero entre %2 y 1 000 000 000.")
                                  .arg(field.accessibleName()).arg(minimum));
            field.setFocus();
            field.selectAll();
            return std::nullopt;
        }
        return value;
    };

    Quantities inventory{};
    TemplateBuilder builder;
    for (const auto product : products) {
        const auto stock = read(window_.stock(product), 0);
        if (!stock)
            return;
        const auto recipe = read(window_.recipe(product), 1);
        if (!recipe)
            return;
        inventory[index(product)] = *stock;
        builder.quantity(product, *recipe);
    }

    std::optional<Quantity> goal;
    if (!window_.goal().text().trimmed().isEmpty()) {
        goal = read(window_.goal(), 0);
        if (!goal)
            return;
    }

    const auto recipe = builder.build();
    if (const auto* error = std::get_if<Error>(&recipe)) {
        window_.showError(error->message);
        return;
    }
    const auto evaluation = calculate({inventory, std::get<BasketTemplate>(recipe), goal});
    if (const auto* result = std::get_if<Calculation>(&evaluation))
        window_.showResult(*result);
    else
        window_.showError(std::get<Error>(evaluation).message);
}

}
