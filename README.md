# Форматирование денег

Учебное приложение на C++17 и Qt 6 Widgets. Принимает сумму в рублях, рассчитывает скидку и показывает сумму каждого платежа. Все денежные операции выполняются над целыми копейками.

## Сборка

Установите Qt 6 с модулем Widgets, CMake 3.16+ и компилятор C++17.

    cmake -S . -B build
    cmake --build build
    ctest --test-dir build --output-on-failure

Если CMake не находит Qt, передайте путь к установке через `-DCMAKE_PREFIX_PATH=/путь/к/Qt`. На macOS с Homebrew-пакетом qtbase можно указать `-DCMAKE_PREFIX_PATH="$(brew --prefix qtbase)"`.

`build/money_app` запускает графическое приложение, `build/money_demo` воспроизводит консольный пример, `build/money_tests` печатает результаты отдельных проверок. В Windows с Visual Studio укажите `--config Release` при сборке, `-C Release` для CTest и запускайте программы из `build/Release`.

## Подключение модуля

Добавьте каталог проекта через `add_subdirectory` и подключите библиотеку командой `target_link_libraries(ваша_цель PRIVATE money_format)`. В исходном файле подключите `#include "money_format.h"`. Модуль использует Qt Core.

| Функция (пространство имён money) | Результат |
| --- | --- |
| format_money(kopecks) | Строка вида «1 234,50 руб.» |
| parse_money(text) | Копейки из строки вида «1 234,50» |
| apply_discount(kopecks, percent) | Сумма после вычитания скидки, округлённой вниз |
| split_equally(kopecks, parts) | Части суммы, первые получают остаток по копейке |
| is_valid_amount(value) | Проверка целого типа и допустимого диапазона |

Допустимая сумма составляет от 0 до 100 000 000 000 копеек. Некорректные параметры первых четырёх функций приводят к `std::invalid_argument` с кодом `ERR_INVALID_ARGUMENT`. Проверка суммы возвращает `false` для недопустимых значений.
