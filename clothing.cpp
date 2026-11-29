#include "clothing.h"

#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <algorithm>

bool ClothingManager::loadFromFile(const QString& filePath) {
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return false;
    }

    const QByteArray jsonData = file.readAll();
    file.close();

    const QJsonDocument doc = QJsonDocument::fromJson(jsonData);
    if (doc.isNull()) {
        return false;
    }

    allClothing.clear();
    const QJsonArray clothingArray = doc.object()["clothing"].toArray();

    for (const QJsonValue& value : clothingArray) {
        const QJsonObject obj = value.toObject();

        ClothingItem item;
        item.id          = obj["id"].toString();
        item.name        = obj["name"].toString();
        item.nameEn      = obj["nameEn"].toString();
        item.category    = obj["category"].toString();
        item.minTemp     = obj["minTemp"].toDouble();
        item.maxTemp     = obj["maxTemp"].toDouble();
        item.imagePath   = obj["image"].toString();
        item.slot        = obj["slot"].toString();
        item.description = obj["description"].toString();

        // Загружаем изображение предмета из Qt-ресурсов
        item.pixmap = QPixmap(item.imagePath);

        allClothing.append(item);
    }

    return true;
}

QList<ClothingItem> ClothingManager::getRecommendedClothing(double celsius) const {
    QList<ClothingItem> recommended;

    // Ищем всю одежду, подходящую для текущей температуры
    for (const ClothingItem& item : allClothing) {
        if (item.isSuitableForTemp(celsius)) {
            recommended.append(item);
        }
    }

    // Сортируем по приоритету слотов: feet < legs < body < accessory < head
    auto slotPriority = [](const QString& slot) -> int {
        if (slot == QLatin1String("feet"))      return 1;
        if (slot == QLatin1String("legs"))      return 2;
        if (slot == QLatin1String("body"))      return 3;
        if (slot == QLatin1String("accessory")) return 4;
        if (slot == QLatin1String("head"))      return 5;
        return 6;
    };

    std::sort(recommended.begin(), recommended.end(),
              [&slotPriority](const ClothingItem& a, const ClothingItem& b) {
                  return slotPriority(a.slot) < slotPriority(b.slot);
              });

    return recommended;
}

QString ClothingManager::getTemperatureDescription(double celsius) {
    if (celsius < 0)  return QStringLiteral("Очень холодно");
    if (celsius < 10) return QStringLiteral("Холодно");
    if (celsius < 18) return QStringLiteral("Прохладно");
    if (celsius < 25) return QStringLiteral("Тепло");
    if (celsius < 35) return QStringLiteral("Жарко");
    return QStringLiteral("Очень жарко");
}
