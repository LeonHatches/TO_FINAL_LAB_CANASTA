#pragma once

#include "model.hpp"

class QIODevice;

namespace canastas {

class CsvInventoryAdapter {
public:
    static Result<Quantities> read(QIODevice& source);
};

}
