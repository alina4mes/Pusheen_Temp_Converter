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
     * @brief Коды результатов проверки — позволяют вызывающему коду
     *        отличить «нет данных» от реальной ошибки и показать
     *        понятное сообщение пользователю.
     */
    enum class Result {
        Valid,          ///< Ввод корректен
        Empty,          ///< Пустое поле — это не ошибка, просто нет данных
        NotANumber,     ///< Нечисловой ввод ("abc", "12.3.4", ...)
        BelowZero       ///< Значение ниже абсолютного нуля (-273.15 °C)
    };

    /**
     * @brief Проверяет строку как числовое значение температуры.
     * @param text       Введённый текст поля.
     * @param[out] value Распарсенное число (если ввод корректен).
     * @param[in] scale  Шкала ("Celsius" / "Fahrenheit" / "Kelvin") для
     *                   проверки на абсолютный ноль.
     * @return Результат проверки (см. enum Result).
     */
    static Result checkTemperature(const QString& text, double& value,
                                   const QString& scale);

    /**
     * @brief Удобная обёртка: true, если значение допустимо.
     */
    static bool validateTemperature(const QString& text, double& value,
                                    const QString& scale);

    /**
     * @brief Формирует человекочитаемое сообщение об ошибке на русском
     *        языке по результату проверки.
     * @param result Результат checkTemperature().
     * @param scale  Название шкалы для уточнения сообщения.
     * @return Текст ошибки; пустая строка, если ошибки нет
     *         (Result::Empty или Result::Valid).
     */
    static QString errorMessage(Result result, const QString& scale);
};

#endif // VALIDATOR_H
