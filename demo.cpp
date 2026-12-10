#include "money_format.h"

#include <QStringList>
#include <QTextStream>
#include <stdexcept>

int main()
{
    using namespace money;
    QTextStream out(stdout);
    const auto amount = parse_money(QStringLiteral("12 345,67"));
    const auto total = apply_discount(amount, 15);
    out << amount << '\n' << total << '\n' << format_money(total) << '\n';

    QStringList items;
    for (const auto part : split_equally(total, 3))
        items << QString::number(part);
    out << '[' << items.join(", ") << "]\n";

    try {
        parse_money(QStringLiteral("12,345"));
    } catch (const std::invalid_argument &error) {
        out << "Ошибка: " << error.what() << '\n';
    }
}
