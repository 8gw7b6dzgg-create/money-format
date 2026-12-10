#include "money_format.h"

#include <QApplication>
#include <QDir>
#include <QFormLayout>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QPushButton>
#include <QSpinBox>
#include <QVBoxLayout>
#include <stdexcept>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    app.setStyle("Fusion");

    QWidget window;
    window.setWindowTitle("Форматирование денег");
    window.resize(760, 455);
    window.setStyleSheet(R"(
        QWidget { background: #f3f5ef; color: #172820; font-size: 15px; }
        QLabel#title { font-size: 30px; font-weight: bold; }
        QLabel#hint { color: #526357; }
        QFrame#card { background: white; border: 1px solid #dce5da; border-radius: 16px; }
        QFrame#card QLabel { background: transparent; }
        QLabel#section { font-size: 17px; font-weight: bold; }
        QLabel#total { color: #246345; font-size: 27px; font-weight: bold; }
        QLineEdit, QSpinBox { background: #f7faf6; border: 1px solid #c9d8cb;
            border-radius: 8px; padding: 8px; }
        QLineEdit:focus, QSpinBox:focus { border: 1px solid #357955; }
        QPushButton { background: #21563b; color: white; border: 0;
            border-radius: 9px; font-weight: bold; padding: 10px; }
        QPushButton:hover { background: #2d704e; }
        QPushButton:focus { border: 2px solid #5ea277; }
        QListWidget { background: white; border: 0; outline: 0; }
        QListWidget::item { padding: 5px 3px; border-bottom: 1px solid #e8eee8; }
        QLabel#error { color: #9c2c26; font-size: 13px; }
    )");

    auto *root = new QVBoxLayout(&window);
    root->setContentsMargins(26, 22, 26, 22);
    root->setSpacing(10);
    auto *title = new QLabel("Форматирование денег");
    title->setObjectName("title");
    root->addWidget(title);
    auto *hint = new QLabel("Введите сумму в рублях, укажите скидку и число частей.");
    hint->setObjectName("hint");
    root->addWidget(hint);
    root->addSpacing(5);

    auto *cards = new QHBoxLayout;
    cards->setSpacing(14);
    root->addLayout(cards, 1);
    auto *inputCard = new QFrame;
    inputCard->setObjectName("card");
    auto *input = new QVBoxLayout(inputCard);
    input->setContentsMargins(16, 15, 16, 15);
    cards->addWidget(inputCard, 1);
    auto *inputTitle = new QLabel("Параметры расчёта");
    inputTitle->setObjectName("section");
    input->addWidget(inputTitle);

    auto *form = new QFormLayout;
    form->setVerticalSpacing(9);
    form->setFieldGrowthPolicy(QFormLayout::AllNonFixedFieldsGrow);
    input->addLayout(form);

    auto *amount = new QLineEdit("12 345,67");
    amount->setPlaceholderText("Например, 1 234,50");
    auto *percent = new QSpinBox;
    percent->setRange(0, 100);
    percent->setSuffix(" %");
    percent->setValue(15);
    auto *count = new QSpinBox;
    count->setRange(1, 100);
    count->setValue(3);
    form->addRow("Сумма, руб.", amount);
    form->addRow("Скидка", percent);
    form->addRow("Части", count);

    auto *calculate = new QPushButton("Рассчитать");
    input->addWidget(calculate);
    auto *errorLabel = new QLabel;
    errorLabel->setObjectName("error");
    errorLabel->setWordWrap(true);
    input->addWidget(errorLabel);
    input->addStretch();

    auto *resultCard = new QFrame;
    resultCard->setObjectName("card");
    auto *result = new QVBoxLayout(resultCard);
    result->setContentsMargins(16, 15, 16, 15);
    cards->addWidget(resultCard, 1);
    auto *resultTitle = new QLabel("К оплате");
    resultTitle->setObjectName("section");
    result->addWidget(resultTitle);
    auto *total = new QLabel;
    total->setObjectName("total");
    result->addWidget(total);
    auto *details = new QLabel;
    details->setObjectName("hint");
    result->addWidget(details);
    result->addSpacing(5);
    auto *parts = new QListWidget;
    parts->setSelectionMode(QAbstractItemView::NoSelection);
    result->addWidget(parts, 1);

    auto update = [&] {
        errorLabel->clear();
        parts->clear();
        try {
            const auto original = money::parse_money(amount->text());
            const auto discounted = money::apply_discount(original, percent->value());
            total->setText(money::format_money(discounted));
            details->setText(QString("Скидка: %1").arg(money::format_money(original - discounted)));

            int number = 1;
            for (const auto part : money::split_equally(discounted, count->value())) {
                parts->addItem(QString("Часть %1   ·   %2").arg(number).arg(money::format_money(part)));
                ++number;
            }
        } catch (const std::invalid_argument &error) {
            total->setText("—");
            details->clear();
            errorLabel->setText(QString("Введите сумму от 0 до 1 000 000 000 руб. "
                                        "После запятой допустимо до двух цифр.\n%1")
                                    .arg(QString::fromLatin1(error.what())));
        }
    };
    QObject::connect(calculate, &QPushButton::clicked, &window, update);
    QObject::connect(amount, &QLineEdit::returnPressed, calculate, &QPushButton::click);
    update();
    window.show();

    const auto args = app.arguments();
    if (args.size() == 3 && args[1] == "--screenshots") {
        const QDir output(args[2]);
        app.processEvents();
        const bool validSaved = window.grab().save(output.filePath("calculation.png"));
        amount->setText("12,345");
        calculate->click();
        app.processEvents();
        const bool errorSaved = window.grab().save(output.filePath("invalid-input.png"));
        return validSaved && errorSaved ? 0 : 1;
    }
    return app.exec();
}
