#pragma once

#include <QString>
#include <variant>

namespace canastas {

struct Error {
    QString message;
    bool operator==(const Error&) const = default;
};

template<class Value>
using Result = std::variant<Value, Error>;

}
