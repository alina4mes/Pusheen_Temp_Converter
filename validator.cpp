#include "validator.h"
#include "converter.h"

bool Validator::validateTemperature(const QString& text, double& value,
                                    const QString& scale) {
    // Пустое поле — не ошибка, просто нет данных для конвертации
    if (text.trimmed().isEmpty()) {
        return false;
    }

    // Парсим число: отбрасываем нечисловые значения ("abc", "12.3.4" и т.п.)
    bool ok = false;
    value = text.trimmed().toDouble(&ok);
    if (!ok) {
        return false;
    }

    // Крайний случай: температура ниже абсолютного нуля физически невозможна
    if (Converter::isBelowAbsoluteZero(value, scale)) {
        return false;
    }

    return true;
}
