#include "money_format.h"

#include <QTextStream>
#include <numeric>
#include <stdexcept>

template <typename Operation>
bool rejects(Operation operation)
{
    try {
        operation();
    } catch (const std::invalid_argument &error) {
        return QByteArray(error.what()) == "ERR_INVALID_ARGUMENT";
    }
    return false;
}

int main()
{
    using namespace money;
    QTextStream out(stdout);
    int failures = 0;
    auto check = [&](int number, bool passed) {
        out << number << (passed ? " PASS\n" : " FAIL\n");
        failures += !passed;
    };

    check(1, format_money(123450) == "1 234,50 руб.");
    check(2, parse_money("1 234,50") == 123450);
    check(3, apply_discount(10000, 15) == 8500);
    check(4, format_money(0) == "0,00 руб." &&
             format_money(MAX_KOPECKS) == "1 000 000 000,00 руб.");
    check(5, apply_discount(999, 50) == 500);
    check(6, split_equally(100, 3) == QVector<qint64>{34, 33, 33});
    check(7, rejects([] { parse_money("12,345"); }));
    check(8, rejects([] { format_money(-1); }));
    check(9, rejects([] { apply_discount(100, 101); }));
    check(10, parse_money(" 5 000 ") == 500000);
    const auto parts = split_equally(10, 4);
    check(11, parts == QVector<qint64>{3, 3, 2, 2} &&
              std::accumulate(parts.begin(), parts.end(), qint64{0}) == 10);
    check(12, apply_discount(12345, 0) == 12345 && apply_discount(12345, 100) == 0);

    check(13, is_valid_amount(MAX_KOPECKS) && !is_valid_amount(MAX_KOPECKS + 1) &&
              !is_valid_amount(-1) && !is_valid_amount(true) &&
              !is_valid_amount(1.0) && !is_valid_amount(QStringLiteral("1")));
    check(14, parse_money("1,") == 100 && parse_money("1,5") == 150 &&
              parse_money("1 000 000 000,00") == MAX_KOPECKS &&
              rejects([] { parse_money("1 000 000 000,01"); }) &&
              rejects([] { parse_money("999999999999999999999"); }) &&
              rejects([] { parse_money(""); }));
    check(15, rejects([] { split_equally(100, 0); }) &&
              rejects([] { split_equally(100, 101); }) &&
              split_equally(1, 3) == QVector<qint64>{1, 0, 0});
    return failures == 0 ? 0 : 1;
}
