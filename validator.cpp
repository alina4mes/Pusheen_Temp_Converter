#include "validator.h"
#include "converter.h"

Validator::Result Validator::checkTemperature(const QString& text, double& value,
                                              const QString& scale) {
    // Пустое поле — не ошибка, просто нет данных для конвертации
    if (text.trimmed().isEmpty()) {
        return Result::Empty;
    }

    // Парсим число: отбрасываем нечисловые значения ("abc", "12.3.4" и т.п.)
    bool ok = false;
    value = text.trimmed().toDouble(&ok);
    if (!ok) {
        return Result::NotANumber;
    }

    // Крайний случай: температура ниже абсолютного нуля физически невозможна
    if (Converter::isBelowAbsoluteZero(value, scale)) {
        return Result::BelowZero;
    }

    return Result::Valid;
}

bool Validator::validateTemperature(const QString& text, double& value,
                                    const QString& scale) {
    return checkTemperature(text, value, scale) == Result::Valid;
}

QString Validator::errorMessage(Result result, const QString& scale) {
    // Название шкалы в именительном падеже и её символ для сообщений
    QString scaleName;
    QString scaleSymbol;
    if (scale == QLatin1String("Celsius")) {
        scaleName = QStringLiteral("Цельсия");
        scaleSymbol = QStringLiteral("°C");
    } else if (scale == QLatin1String("Fahrenheit")) {
        scaleName = QStringLiteral("Фаренгейта");
        scaleSymbol = QStringLiteral("°F");
    } else if (scale == QLatin1String("Kelvin")) {
        scaleName = QStringLiteral("Кельвина");
        scaleSymbol = QStringLiteral("K");
    } else {
        scaleName = scale; // Неизвестная шкала — используем как есть
    }

    switch (result) {
    case Result::NotANumber:
        return QStringLiteral("Некорректный ввод: значение должно быть числом "
                              "(например, 25 или -3.5).");
    case Result::BelowZero:
        return QStringLiteral("Температура ниже абсолютного нуля невозможна! "
                              "Минимальное значение для шкалы %1: %2%3.")
            .arg(scaleName)
            .arg(Converter::absoluteZeroForScale(scale), 0, 'g', 2)
            .arg(scaleSymbol);
    case Result::Empty:
    case Result::Valid:
        return QString(); // Ошибки нет
    }
    return QString();
}
