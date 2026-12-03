#include "csv_inventory.hpp"

#include <QIODevice>
#include <QStringConverter>
#include <QStringList>
#include <algorithm>

namespace canastas {

Result<Quantities> CsvInventoryAdapter::read(QIODevice& source)
{
    constexpr qint64 maxBytes = 4096;
    if (!source.isReadable())
        return Error{QStringLiteral("No se pudo leer el inventario.")};

    const auto buffer = source.read(maxBytes + 1);
    if (buffer.size() > maxBytes || !source.atEnd())
        return Error{QStringLiteral("Use un inventario CSV de hasta 4096 bytes.")};

    QStringDecoder decoder(QStringDecoder::Utf8, QStringConverter::Flag::Stateless);
    QString text = decoder(buffer);
    if (decoder.hasError() || text.contains(QChar::Null))
        return Error{QStringLiteral("Guarde el inventario como texto UTF-8.")};
    if (text.startsWith(QChar::ByteOrderMark))
        text.remove(0, 1);

    const auto lines = text.split(u'\n');
    const auto header = lines.front().trimmed().split(u',');
    if (header.size() != 2 || header[0].trimmed() != QStringLiteral("producto")
        || header[1].trimmed() != QStringLiteral("stock")) {
        return Error{QStringLiteral("Encabezado esperado: producto,stock.")};
    }

    Quantities stock{};
    std::array<bool, products.size()> seen{};
    for (qsizetype row = 1; row < lines.size(); ++row) {
        const auto line = lines[row].trimmed();
        if (line.isEmpty())
            continue;

        const auto cells = line.split(u',');
        const auto prefix = QStringLiteral("Fila %1: ").arg(row + 1);
        if (cells.size() != 2)
            return Error{prefix + QStringLiteral("use dos columnas separadas por coma.")};

        const auto key = cells[0].trimmed();
        const auto product = std::ranges::find_if(products, [&](auto id) {
            return name(id).toLower() == key;
        });
        if (product == products.end())
            return Error{prefix + QStringLiteral("use arroz, aceite o fideos como producto.")};

        const auto i = index(*product);
        if (seen[i])
            return Error{prefix + QStringLiteral("el producto %1 está duplicado.").arg(key)};

        const auto quantity = parseQuantity(cells[1]);
        if (!quantity)
            return Error{prefix + QStringLiteral("stock de %1 fuera de formato o rango.").arg(key)};

        seen[i] = true;
        stock[i] = *quantity;
    }

    for (const auto product : products) {
        if (!seen[index(product)])
            return Error{QStringLiteral("Falta el producto %1 en el CSV.").arg(name(product))};
    }
    return stock;
}

}
