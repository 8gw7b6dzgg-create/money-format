#include "money_format.h"

#include <QRegularExpression>
#include <stdexcept>

namespace money {
namespace {
void require(bool condition)
{
    if (!condition)
        throw std::invalid_argument("ERR_INVALID_ARGUMENT");
}
}

bool is_valid_amount(const QVariant &value)
{
    switch (value.typeId()) {
    case QMetaType::SChar:
    case QMetaType::UChar:
    case QMetaType::Char:
    case QMetaType::Short:
    case QMetaType::UShort:
    case QMetaType::Int:
    case QMetaType::UInt:
    case QMetaType::Long:
    case QMetaType::ULong:
    case QMetaType::LongLong:
    case QMetaType::ULongLong: {
        bool ok = false;
        const auto amount = value.toULongLong(&ok);
        return ok && amount <= MAX_KOPECKS;
    }
    default:
        return false;
    }
}

QString format_money(qint64 kopecks)
{
    require(is_valid_amount(kopecks));
    QString rubles = QString::number(kopecks / KOPECKS_PER_RUBLE);
    for (qsizetype position = rubles.size() - 3; position > 0; position -= 3)
        rubles.insert(position, ' ');
    const auto fraction = QString::number(kopecks % KOPECKS_PER_RUBLE);
    return rubles + ',' + fraction.rightJustified(2, '0') + QStringLiteral(" руб.");
}

qint64 parse_money(const QString &text)
{
    static const QRegularExpression pattern(
        QStringLiteral(R"(\A([0-9]+|[0-9]{1,3}(?: [0-9]{3})+)(?:,([0-9]{0,2}))?\z)"));
    const auto match = pattern.match(text.trimmed());
    require(match.hasMatch());
    QString rublesText = match.captured(1);
    rublesText.remove(' ');
    bool ok = false;
    const auto rubles = rublesText.toLongLong(&ok);
    // Ограничиваем рубли до умножения, чтобы избежать переполнения.
    require(ok && rubles <= MAX_KOPECKS / KOPECKS_PER_RUBLE);
    const auto fraction = match.captured(2).leftJustified(2, '0').toInt();
    const auto amount = rubles * KOPECKS_PER_RUBLE + fraction;
    require(is_valid_amount(amount));
    return amount;
}

qint64 apply_discount(qint64 kopecks, int percent)
{
    require(is_valid_amount(kopecks) && percent >= 0 && percent <= 100);
    return kopecks - kopecks * percent / 100;
}

QVector<qint64> split_equally(qint64 kopecks, int parts)
{
    require(is_valid_amount(kopecks) && parts >= 1 && parts <= 100);
    QVector<qint64> result(parts, kopecks / parts);
    for (int index = 0; index < kopecks % parts; ++index)
        ++result[index];
    return result;
}
}
