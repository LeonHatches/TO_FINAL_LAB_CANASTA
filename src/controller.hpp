#pragma once

#include <QObject>

namespace canastas {

class Window;

class Controller final : public QObject {
public:
    explicit Controller(Window& window);
    void importInventory(const QString& path);

private:
    void evaluate();
    Window& window_;
};

}
