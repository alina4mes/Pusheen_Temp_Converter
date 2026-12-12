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
    /// Результат проверки: тип ошибки или успех
    enum class Status {
        Valid,          ///< Ввод корректен
        Empty,          ///< Пустое поле — не ошибка, просто нет данных
        NotANumber,     ///< Нечисловой ввод ("abc", "12.3.4" и т.п.)
        BelowZero       ///< Значение ниже абсолютного нуля
    };

    /**
     * @brief Проверяет строку как числовое значение температуры.
     * @param text       Введённый текст поля.
     * @param[out] value Распарсенное число (если ввод корректен).
     * @param[in] scale  Шкала ("Celsius" / "Fahrenheit" / "Kelvin") для
     *                   проверки на абсолютный ноль.
     * @return Статус валидации (см. Status).
     */
    static Status checkTemperature(const QString& text, double& value,
                                   const QString& scale);

    /**
     * @brief Возвращает человекочитаемое сообщение об ошибке на английском
     *        для заданного статуса (для статусов без ошибки — пустая строка).
     */
    static QString errorMessage(Status status, const QString& scale);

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
