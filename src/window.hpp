#pragma once

#include "model.hpp"

#include <QWidget>

class QGridLayout;
class QLabel;
class QLineEdit;
class QPushButton;
class QVBoxLayout;

namespace canastas {

class Window final : public QWidget {
public:
    Window();

    QLineEdit& stock(Product product) const { return *stock_[index(product)]; }
    QLineEdit& recipe(Product product) const { return *recipe_[index(product)]; }
    QLineEdit& goal() const { return *goal_; }
    QPushButton& calculateButton() const { return *calculate_; }

    QPushButton& importButton() const { return *import_; }
    void showImported(const Quantities& stock);
    void showResult(const Calculation& result);
    void showError(const QString& message);
    void clearResult();

private:
    std::array<QLineEdit*, products.size()> stock_{};
    std::array<QLineEdit*, products.size()> recipe_{};
    QLineEdit* goal_;
    QPushButton* calculate_;
    QPushButton* import_;
    QLabel* capacity_;
    QLabel* limiting_;
    QLabel* shortages_;
    QLabel* message_;
};

}
