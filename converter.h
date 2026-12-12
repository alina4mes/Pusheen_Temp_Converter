#ifndef CONVERTER_H
#define CONVERTER_H

#include <QString>

/**
 * @brief Абстрактный интерфейс температуры (полиморфизм).
 *
 * Задаёт единый контракт для всех температурных шкал: каждая шкала умеет
 * вернуть своё значение и перевести его в Цельсий, Фаренгейт и Кельвин.
 */
class ITemperature {
public:
    virtual ~ITemperature() = default;

    virtual double getValue() const = 0;      ///< Исходное значение в своей шкале
    virtual double toCelsius() const = 0;     ///< Перевод в шкалу Цельсия
    virtual double toFahrenheit() const = 0;  ///< Перевод в шкалу Фаренгейта
    virtual double toKelvin() const = 0;      ///< Перевод в абсолютную шкалу Кельвина
    virtual QString getUnitName() const = 0;  ///< Название шкалы
};

/**
 * @brief Шкала Цельсия.
 *
 * Формулы:
 *   °F = °C * 9/5 + 32
 *   K  = °C + 273.15
 */
class Celsius : public ITemperature {
    double value;
public:
    explicit Celsius(double v) : value(v) {}

    double getValue() const override { return value; }
    QString getUnitName() const override { return QStringLiteral("Celsius"); }

    double toCelsius() const override { return value; }
    double toFahrenheit() const override { return value * 9.0 / 5.0 + 32.0; }
    double toKelvin() const override { return value + 273.15; }
};

/**
 * @brief Шкала Фаренгейта.
 *
 * Формулы:
 *   °C = (°F - 32) * 5/9
 *   K  = (°F - 32) * 5/9 + 273.15
 */
class Fahrenheit : public ITemperature {
    double value;
public:
    explicit Fahrenheit(double v) : value(v) {}

    double getValue() const override { return value; }
    QString getUnitName() const override { return QStringLiteral("Fahrenheit"); }

    double toCelsius() const override { return (value - 32.0) * 5.0 / 9.0; }
    double toFahrenheit() const override { return value; }
    double toKelvin() const override { return (value - 32.0) * 5.0 / 9.0 + 273.15; }
};

/**
 * @brief Абсолютная термодинамическая шкала Кельвина.
 *
 * Формулы:
 *   °C = K - 273.15
 *   °F = (K - 273.15) * 9/5 + 32
 */
class Kelvin : public ITemperature {
    double value;
public:
    explicit Kelvin(double v) : value(v) {}

    double getValue() const override { return value; }
    QString getUnitName() const override { return QStringLiteral("Kelvin"); }

    double toCelsius() const override { return value - 273.15; }
    double toFahrenheit() const override { return (value - 273.15) * 9.0 / 5.0 + 32.0; }
    double toKelvin() const override { return value; }
};

/**
 * @brief Фасад конвертера: чистая бизнес-логика перевода между шкалами.
 *
 * Класс не зависит от Qt UI — только формулы и константы.
 */
class Converter {
public:
    /// Абсолютный ноль в шкале Цельсия
    static constexpr double ABSOLUTE_ZERO_CELSIUS = -273.15;
    /// Абсолютный ноль в шкале Фаренгейта
    static constexpr double ABSOLUTE_ZERO_FAHRENHEIT = -459.67;
    /// Абсолютный ноль в шкале Кельвина
    static constexpr double ABSOLUTE_ZERO_KELVIN = 0.0;

    // Прямые переводы между шкалами (через промежуточную нормализацию)
    static double celsiusToFahrenheit(double celsius);
    static double celsiusToKelvin(double celsius);
    static double fahrenheitToCelsius(double fahrenheit);
    static double fahrenheitToKelvin(double fahrenheit);
    static double kelvinToCelsius(double kelvin);
    static double kelvinToFahrenheit(double kelvin);

    /// Проверка: не ниже ли значение абсолютного нуля для данной шкалы
    /// (допускается малая погрешность округления)
    static bool isBelowAbsoluteZero(double value, const QString& scale);

    /// Абсолютный ноль в пересчёте на выбранную шкалу — используется
    /// в сообщениях об ошибке, чтобы показать пользователю минимально
    /// допустимое значение именно для его шкалы
    static double absoluteZeroForScale(const QString& scale);
};

#endif // CONVERTER_H
