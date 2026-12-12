#include "converter.h"

// ==================== Реализация конвертера (чистая математика) ====================

double Converter::celsiusToFahrenheit(double celsius) {
    return Celsius(celsius).toFahrenheit();
}

double Converter::celsiusToKelvin(double celsius) {
    return Celsius(celsius).toKelvin();
}

double Converter::fahrenheitToCelsius(double fahrenheit) {
    return Fahrenheit(fahrenheit).toCelsius();
}

double Converter::fahrenheitToKelvin(double fahrenheit) {
    return Fahrenheit(fahrenheit).toKelvin();
}

double Converter::kelvinToCelsius(double kelvin) {
    return Kelvin(kelvin).toCelsius();
}

double Converter::kelvinToFahrenheit(double kelvin) {
    return Kelvin(kelvin).toFahrenheit();
}

bool Converter::isBelowAbsoluteZero(double value, const QString& scale) {
    // Небольшой допуск на погрешность округления (1e-9 градуса достаточно)
    constexpr double epsilon = 1e-9;

    if (scale == QLatin1String("Celsius")) {
        return value < ABSOLUTE_ZERO_CELSIUS - epsilon;
    }
    if (scale == QLatin1String("Fahrenheit")) {
        return value < ABSOLUTE_ZERO_FAHRENHEIT - epsilon;
    }
    if (scale == QLatin1String("Kelvin")) {
        return value < ABSOLUTE_ZERO_KELVIN - epsilon;
    }
    return false; // Неизвестная шкала — не считаем значение некорректным
}

double Converter::absoluteZeroForScale(const QString& scale) {
    if (scale == QLatin1String("Fahrenheit")) {
        return ABSOLUTE_ZERO_FAHRENHEIT;
    }
    if (scale == QLatin1String("Kelvin")) {
        return ABSOLUTE_ZERO_KELVIN;
    }
    return ABSOLUTE_ZERO_CELSIUS; // По умолчанию — шкала Цельсия
}
