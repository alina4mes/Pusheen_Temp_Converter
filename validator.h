#ifndef VALIDATOR_H
#define VALIDATOR_H

#include <QString>

/**
 * @brief Модуль валидации пользовательского ввода.
 *
 * Отвечает только за проверку корректности введённой температуры:
 * пустые поля, нечисловые значения и температура ниже абсолютного нуля.
 * Не зависит от Qt UI (только QString/double), поэтому легко тестируется.
 */
class Validator {
public:
    /**
     * @brief Проверяет строку как числовое значение температуры.
     * @param text       Введённый текст поля.
     * @param[out] value Распарсенное число (если ввод корректен).
     * @param[in] scale  Шкала ("Celsius" / "Fahrenheit" / "Kelvin") для
     *                   проверки на абсолютный ноль.
     * @return true, если значение допустимо; иначе false.
     */
    static bool validateTemperature(const QString& text, double& value,
                                    const QString& scale);
};

#endif // VALIDATOR_H
