#pragma once

#include <QObject>

namespace canastas {

class Window;

class Controller final : public QObject {
public:
    explicit Controller(Window& window);

private:
    void evaluate();
    Window& window_;
};

}
