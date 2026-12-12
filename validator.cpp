#include "validator.h"
#include "converter.h"

Validator::Status Validator::checkTemperature(const QString& text, double& value,
                                              const QString& scale) {
    // Пустое поле — не ошибка, просто нет данных для конвертации
    if (text.trimmed().isEmpty()) {
        return Status::Empty;
    }

    // Парсим число: отбрасываем нечисловые значения ("abc", "12.3.4" и т.п.)
    bool ok = false;
    value = text.trimmed().toDouble(&ok);
    if (!ok) {
        return Status::NotANumber;
    }

    // Крайний случай: температура ниже абсолютного нуля физически невозможна
    if (Converter::isBelowAbsoluteZero(value, scale)) {
        return Status::BelowZero;
    }

    return Status::Valid;
}

QString Validator::errorMessage(Status status, const QString& scale) {
    switch (status) {
    case Status::NotANumber:
        return QStringLiteral("Invalid input: please enter a numeric temperature value.");
    case Status::BelowZero: {
        // Название шкалы и её абсолютный ноль — подсказка пользователю
        QString unit;
        double zeroPoint = 0.0;
        if (scale == QLatin1String("Celsius")) {
            unit = QStringLiteral("°C");
            zeroPoint = Converter::ABSOLUTE_ZERO_CELSIUS;
        } else if (scale == QLatin1String("Fahrenheit")) {
            unit = QStringLiteral("°F");
            zeroPoint = Converter::ABSOLUTE_ZERO_FAHRENHEIT;
        } else if (scale == QLatin1String("Kelvin")) {
            unit = QStringLiteral("K");
            zeroPoint = Converter::ABSOLUTE_ZERO_KELVIN;
        }
        return QStringLiteral("Temperature below absolute zero (%1%2) is not possible.")
            .arg(QString::number(zeroPoint, 'f', 2), unit);
    }
    case Status::Valid:
    case Status::Empty:
    default:
        return QString(); // Ошибки нет
    }
}

bool Validator::validateTemperature(const QString& text, double& value,
                                    const QString& scale) {
    return checkTemperature(text, value, scale) == Status::Valid;
}
