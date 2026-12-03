#include "window.hpp"

#include <QFrame>
#include <QGridLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QStringList>
#include <QVBoxLayout>

#include <algorithm>

namespace canastas {
namespace {

QLabel* label(const QString& text, const char* id, QVBoxLayout& layout)
{
    auto* widget = new QLabel(text);
    widget->setObjectName(QString::fromLatin1(id));
    widget->setWordWrap(true);
    widget->setTextFormat(Qt::PlainText);
    layout.addWidget(widget);
    return widget;
}

QLineEdit* quantityField(const QString& id, const QString& accessibleName, const QString& value)
{
    auto* field = new QLineEdit(value);
    field->setObjectName(id);
    field->setAccessibleName(accessibleName);
    field->setPlaceholderText(QStringLiteral("—"));
    field->setInputMethodHints(Qt::ImhDigitsOnly);
    return field;
}

}

Window::Window()
{
    setObjectName(QStringLiteral("window"));
    setWindowTitle(QStringLiteral("Canastas Solidarias Arequipa"));
    resize(720, 566);
    setMinimumWidth(610);

    auto* outer = new QVBoxLayout(this);
    outer->setContentsMargins(24, 20, 24, 20);
    outer->setSpacing(11);

    label(QStringLiteral("Canastas Solidarias Arequipa"), "title", *outer);
    label(QStringLiteral("Campaña simulada · Capacidad de armado"), "subtitle", *outer);

    auto* inventory = new QFrame;
    inventory->setObjectName(QStringLiteral("inventory"));
    auto* form = new QGridLayout(inventory);
    form->setContentsMargins(16, 12, 16, 12);
    form->setHorizontalSpacing(12);
    form->setVerticalSpacing(8);
    form->setColumnStretch(0, 2);
    form->setColumnStretch(1, 1);
    form->setColumnStretch(2, 1);
    form->addWidget(new QLabel(QStringLiteral("Producto y unidad")), 0, 0);
    form->addWidget(new QLabel(QStringLiteral("Stock")), 0, 1);
    form->addWidget(new QLabel(QStringLiteral("Por canasta")), 0, 2);

    for (const auto product : products) {
        const auto i = index(product);
        const auto row = static_cast<int>(i) + 1;
        const auto id = QString::number(i);
        const auto productLabel = name(product);
        auto* info = new QLabel(QStringLiteral("%1 · %2").arg(productLabel, unit(product)));
        stock_[i] = quantityField(QStringLiteral("stock") + id,
                                  QStringLiteral("Stock de %1").arg(productLabel), {});
        recipe_[i] = quantityField(QStringLiteral("recipe") + id,
                                   QStringLiteral("%1 por canasta").arg(productLabel),
                                   QString::number(standardRecipe[i]));
        form->addWidget(info, row, 0);
        form->addWidget(stock_[i], row, 1);
        form->addWidget(recipe_[i], row, 2);
    }

    goal_ = quantityField(QStringLiteral("goal"), QStringLiteral("Meta opcional de canastas"), {});
    goal_->setPlaceholderText(QStringLiteral("Sin meta"));
    auto* goalLabel = new QLabel(QStringLiteral("&Meta de canastas (opcional)"));
    goalLabel->setBuddy(goal_);
    form->addWidget(goalLabel, 4, 0);
    form->addWidget(goal_, 4, 1, 1, 2);
    outer->addWidget(inventory);

    auto* actions = new QHBoxLayout;
    calculate_ = new QPushButton(QStringLiteral("&Calcular"));
    calculate_->setObjectName(QStringLiteral("calculate"));
    import_ = new QPushButton(QStringLiteral("Cargar &CSV"));
    import_->setObjectName(QStringLiteral("importCsv"));
    actions->addWidget(import_);
    actions->addStretch();
    actions->addWidget(calculate_);
    outer->addLayout(actions);

    message_ = label({}, "message", *outer);
    message_->hide();

    auto* panel = new QFrame;
    panel->setObjectName(QStringLiteral("result"));
    auto* outcome = new QVBoxLayout(panel);
    outcome->setContentsMargins(16, 12, 16, 12);
    label(QStringLiteral("Canastas completas"), "resultTitle", *outcome);
    capacity_ = label({}, "capacity", *outcome);
    limiting_ = label({}, "limiting", *outcome);
    shortages_ = label({}, "shortages", *outcome);
    outer->addWidget(panel);
    outer->addStretch();
    clearResult();

    setStyleSheet(QStringLiteral(R"(
        QWidget#window { background: #f2f5f0; font: 11pt "Segoe UI"; color: #20382f; }
        QLabel { color: #20382f; }
        QLabel#title { font-size: 23pt; font-weight: 700; color: #163d30; }
        QLabel#subtitle { color: #426455; }
        QFrame#inventory, QFrame#result { background: #ffffff; border: 1px solid #c8d9d0;
                                           border-radius: 12px; }
        QFrame#result { background: #e5f0e9; }
        QLineEdit { border: 1px solid #9ab2a7; border-radius: 6px; padding: 5px 8px;
                   background: white; color: #152f25; }
        QLineEdit:focus, QPushButton:focus { border: 2px solid #557944; }
        QPushButton { background: #22523f; color: white; border: 2px solid #22523f;
                      padding: 6px 18px; border-radius: 7px; font-weight: 600; }
        QPushButton:hover { background: #2c624d; }
        QPushButton#importCsv { background: #ffffff; color: #22523f; border-color: #9ab2a7; }
        QPushButton#importCsv:hover { background: #e5f0e9; }
        QLabel#resultTitle { font-weight: 600; }
        QLabel#capacity { font-size: 26pt; font-weight: 700; color: #163d30; }
        QLabel#message { background: #f8e6db; color: #7c2d18; padding: 8px; border-radius: 6px; }
    )"));
    stock_[0]->setFocus();
}

void Window::showImported(const Quantities& stock)
{
    for (const auto product : products)
        this->stock(product).setText(QString::number(stock[index(product)]));
    clearResult();
    limiting_->setText(QStringLiteral("Inventario cargado. Revise las entradas y seleccione Calcular."));
}

void Window::clearResult()
{
    message_->hide();
    capacity_->setText(QStringLiteral("—"));
    limiting_->setText(QStringLiteral("Ingrese el stock y seleccione Calcular."));
    shortages_->clear();
}

void Window::showResult(const Calculation& result)
{
    message_->hide();
    capacity_->setText(QString::number(result.baskets));
    QStringList names;
    for (const auto product : result.limiting)
        names << name(product);
    limiting_->setText(QStringLiteral("Productos limitantes: %1.").arg(names.join(QStringLiteral(", "))));

    if (!result.shortages) {
        shortages_->setText(QStringLiteral("Ingrese una meta para ver los faltantes."));
        return;
    }
    QStringList values;
    auto orderedProducts = products;
    const auto& shortages = *result.shortages;
    std::stable_sort(orderedProducts.begin(), orderedProducts.end(), [&](auto left, auto right) {
        return shortages[index(left)] > shortages[index(right)];
    });
    for (const auto product : orderedProducts) {
        values << QStringLiteral("%1: %2 %3").arg(name(product))
                      .arg(result.shortages->at(index(product))).arg(unit(product));
    }
    shortages_->setText(QStringLiteral("Faltantes para la meta\n%1").arg(values.join(QStringLiteral(" · "))));
}

void Window::showError(const QString& message)
{
    clearResult();
    message_->setText(message);
    message_->show();
}

}
