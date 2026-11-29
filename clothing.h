#ifndef CLOTHING_H
#define CLOTHING_H

#include <QString>
#include <QList>
#include <QPixmap>

/**
 * @brief Структура одного элемента одежды.
 */
struct ClothingItem {
    QString id;
    QString name;
    QString nameEn;
    QString category;
    double minTemp = 0.0;   // Нижняя граница подходящей температуры (°C)
    double maxTemp = 0.0;   // Верхняя граница подходящей температуры (°C)
    QString imagePath;
    QString slot;           // head, body, legs, accessory, feet
    QString description;
    QPixmap pixmap;         // Загруженное изображение предмета

    /// Подходит ли предмет для заданной температуры в °C
    bool isSuitableForTemp(double celsius) const {
        return celsius >= minTemp && celsius <= maxTemp;
    }
};

/**
 * @brief Менеджер одежды: загрузка каталога из JSON и подбор рекомендаций.
 *
 * Отвечает за данные (каталог предметов) и логику подбора по температуре,
 * не взаимодействуя напрямую с виджетами.
 */
class ClothingManager {
private:
    QList<ClothingItem> allClothing;

public:
    /// Загружает каталог одежды из JSON-ресурса. Возвращает false при ошибке.
    bool loadFromFile(const QString& filePath);

    /// Подбирает подходящую одежду для температуры в °C
    /// (с сортировкой по приоритету слотов).
    QList<ClothingItem> getRecommendedClothing(double celsius) const;

    /// Человекочитаемое описание температурного диапазона
    static QString getTemperatureDescription(double celsius);

    QList<ClothingItem> getAllClothing() const { return allClothing; }
};

#endif // CLOTHING_H
