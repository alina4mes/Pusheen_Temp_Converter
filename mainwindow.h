#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QWidget>
#include <QMap>
#include <memory>

#include "converter.h"
#include "clothing.h"

class QLineEdit;
class QLabel;

/**
 * @brief Главное окно приложения: конвертер температуры + советчик одежды для кота.
 *
 * Отвечает только за UI и связывание пользовательского ввода с бизнес-логикой
 * (Converter / Validator / ClothingManager).
 */
class MainWindow : public QWidget {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow() override = default;

private slots:
    // Слоты реакции на изменение текста в полях ввода
    void onCelsiusChanged(const QString& text);
    void onFahrenheitChanged(const QString& text);
    void onKelvinChanged(const QString& text);

private:
    // Поля ввода температур
    QLineEdit* celsiusEdit = nullptr;
    QLineEdit* fahrenheitEdit = nullptr;
    QLineEdit* kelvinEdit = nullptr;

    // Текущая температура (владение — через unique_ptr, утечки больше нет)
    std::unique_ptr<ITemperature> currentTemp;

    ClothingManager clothingManager;

    // Слоты экипировки (предпросмотр одежды по категориям)
    QLabel* headSlot = nullptr;
    QLabel* bodySlot = nullptr;
    QLabel* legsSlot = nullptr;
    QLabel* feetSlot = nullptr;
    QLabel* accessorySlot = nullptr;

    // Кот и описание температуры
    QLabel* catLabel = nullptr;
    QLabel* tempDescriptionLabel = nullptr;

    // Текущая одежда в слотах (ключ — название слота)
    QMap<QString, ClothingItem> equippedItems;

    // Флаг защиты от рекурсивных срабатываний textChanged при программном setText
    bool isUpdating = false;

    // Построение интерфейса
    void createUI();

    // Фабрики стилизованных виджетов (убирают дублирование стилей)
    QLineEdit* createStyledLineEdit();
    QLabel* createEquipmentSlot(const QString& slotName);

    // Общая логика: пересчёт всех шкал из одной и обновление одежды
    void updateFromScale(double value, const QString& scale);
    void setFieldText(QLineEdit* edit, const QString& text);
    void clearAllFieldsExcept(const QList<QLineEdit*>& keep);

    // Проверка ввода + показ сообщения об ошибке (если она есть).
    // Возвращает true, если значение корректно и можно продолжать конвертацию.
    bool validateAndReport(const QString& text, double& value, const QString& scale);

    void updateEquipmentSlots(double celsius);
    void updateCatImage();
};

#endif // MAINWINDOW_H
