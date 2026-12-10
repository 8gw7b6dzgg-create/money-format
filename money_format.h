#pragma once

#include <QString>
#include <QVariant>
#include <QVector>

namespace money {
inline constexpr qint64 MAX_KOPECKS = 100'000'000'000;
inline constexpr qint64 KOPECKS_PER_RUBLE = 100;

bool is_valid_amount(const QVariant &value);
QString format_money(qint64 kopecks);
qint64 parse_money(const QString &text);
qint64 apply_discount(qint64 kopecks, int percent);
QVector<qint64> split_equally(qint64 kopecks, int parts);
}
