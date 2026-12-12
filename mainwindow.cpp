#include "mainwindow.h"
#include "validator.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QFont>
#include <QPixmap>
#include <QPainter>
#include <QPalette>
#include <QColor>
#include <QMessageBox>

namespace {
/// Количество знаков после запятой при отображении конвертированных значений
constexpr int kDisplayPrecision = 2;
}

// ==================== Конструктор ====================

MainWindow::MainWindow(QWidget* parent) : QWidget(parent) {
    createUI();
}

// ==================== Построение интерфейса ====================

QLineEdit* MainWindow::createStyledLineEdit() {
    QLineEdit* edit = new QLineEdit();
    edit->setPlaceholderText(QStringLiteral("Enter the temperature..."));
    edit->setFixedWidth(160);
    edit->setFixedHeight(45);

    // Единый розовый стиль полей ввода (Pusheen-тема)
    edit->setStyleSheet(
        "QLineEdit { "
        "  color: #2C2C2E; "
        "  background-color: #FFFFFF; "
        "  border: 2px solid #FFB6C1; "
        "  border-radius: 10px; "
        "  padding: 8px 12px; "
        "  font-size: 14px; "
        "}"
        "QLineEdit:focus { "
        "  border: 2px solid #FF1493; "
        "}"
    );

    QPalette palette = edit->palette();
    palette.setColor(QPalette::PlaceholderText, QColor("#8B5A6B"));
    edit->setPalette(palette);

    return edit;
}

QLabel* MainWindow::createEquipmentSlot(const QString& slotName) {
    QLabel* slot = new QLabel();
    slot->setFixedSize(80, 80);
    slot->setAlignment(Qt::AlignCenter);
    slot->setStyleSheet(
        "QLabel { "
        "  background-color: #FFFFFF; "
        "  border: 3px solid #FF69B4; "
        "  border-radius: 12px; "
        "}"
        "QLabel:hover { "
        "  border: 3px solid #FF1493; "
        "  background-color: #FFF0F5; "
        "}"
    );
    slot->setToolTip(slotName);
    return slot;
}

void MainWindow::createUI() {
    setWindowTitle(QStringLiteral("Temperature Converter & Clothing Advisor"));
    setFixedSize(900, 600);
    setStyleSheet(QStringLiteral("QWidget { background-color: #FFE7ED; }"));

    // Загружаем каталог одежды из Qt-ресурса
    const QString clothingFile = QStringLiteral(":/resources/clothing.json");
    if (!clothingManager.loadFromFile(clothingFile)) {
        QMessageBox::warning(this, QStringLiteral("Warning"),
                             QStringLiteral("Could not load clothing file!"));
    }

    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(20);
    mainLayout->setContentsMargins(30, 30, 30, 30);

    // Заголовок
    QLabel* titleLabel = new QLabel(QStringLiteral("Temperature Converter & Clothing Advisor"));
    titleLabel->setAlignment(Qt::AlignCenter);
    QFont titleFont = titleLabel->font();
    titleFont.setPointSize(24);
    titleFont.setBold(true);
    titleLabel->setFont(titleFont);
    titleLabel->setStyleSheet(QStringLiteral("color: #D81B60;"));
    mainLayout->addWidget(titleLabel);

    // Центральная часть: слоты + кот + слоты
    QHBoxLayout* centerLayout = new QHBoxLayout();
    centerLayout->setSpacing(30);
    centerLayout->setAlignment(Qt::AlignCenter);

    // === ЛЕВЫЕ СЛОТЫ ===
    QVBoxLayout* leftSlotsLayout = new QVBoxLayout();
    leftSlotsLayout->setSpacing(20);
    leftSlotsLayout->setAlignment(Qt::AlignVCenter);

    headSlot = createEquipmentSlot(QStringLiteral("Head"));
    leftSlotsLayout->addWidget(headSlot);

    bodySlot = createEquipmentSlot(QStringLiteral("Body"));
    leftSlotsLayout->addWidget(bodySlot);

    feetSlot = createEquipmentSlot(QStringLiteral("Feet"));
    leftSlotsLayout->addWidget(feetSlot);

    centerLayout->addLayout(leftSlotsLayout);

    // === ЦЕНТР: КОТ ===
    QVBoxLayout* centerCatLayout = new QVBoxLayout();
    centerCatLayout->setAlignment(Qt::AlignCenter);

    catLabel = new QLabel();
    catLabel->setFixedSize(300, 350);
    catLabel->setAlignment(Qt::AlignCenter);

    QPixmap catPixmap(QStringLiteral(":/resources/kot_pusheen2.png"));
    if (!catPixmap.isNull()) {
        catLabel->setPixmap(catPixmap.scaled(280, 330, Qt::KeepAspectRatio,
                                             Qt::SmoothTransformation));
    }

    centerCatLayout->addWidget(catLabel);

    // Описание температуры
    tempDescriptionLabel = new QLabel(QStringLiteral("Enter temperature to dress the cat!"));
    tempDescriptionLabel->setAlignment(Qt::AlignCenter);
    tempDescriptionLabel->setStyleSheet(
        "QLabel { "
        "  background-color: #FFFFFF; "
        "  border: 3px solid #FF69B4; "
        "  border-radius: 15px; "
        "  padding: 12px 20px; "
        "  font-size: 16px; "
        "  font-weight: bold; "
        "  color: #D81B60; "
        "}"
    );
    centerCatLayout->addWidget(tempDescriptionLabel);

    centerLayout->addLayout(centerCatLayout);

    // === ПРАВЫЕ СЛОТЫ ===
    QVBoxLayout* rightSlotsLayout = new QVBoxLayout();
    rightSlotsLayout->setSpacing(20);
    rightSlotsLayout->setAlignment(Qt::AlignVCenter);

    accessorySlot = createEquipmentSlot(QStringLiteral("Accessory"));
    rightSlotsLayout->addWidget(accessorySlot);

    legsSlot = createEquipmentSlot(QStringLiteral("Legs"));
    rightSlotsLayout->addWidget(legsSlot);

    // Пустая метка для визуального баланса колонок
    QLabel* emptySlot = new QLabel();
    emptySlot->setFixedSize(80, 80);
    rightSlotsLayout->addWidget(emptySlot);

    centerLayout->addLayout(rightSlotsLayout);

    mainLayout->addLayout(centerLayout);

    // === ПОЛЯ ВВОДА ТЕМПЕРАТУРЫ ===
    celsiusEdit = createStyledLineEdit();
    fahrenheitEdit = createStyledLineEdit();
    kelvinEdit = createStyledLineEdit();

    QHBoxLayout* inputLayout = new QHBoxLayout();
    inputLayout->setAlignment(Qt::AlignCenter);
    inputLayout->setSpacing(10);
    inputLayout->setContentsMargins(20, 10, 20, 10);

    // Вспомогательная фабрика: блок "метка + поле ввода"
    auto createInputBlock = [](const QString& label, QLineEdit* edit) -> QWidget* {
        QWidget* block = new QWidget();
        QHBoxLayout* blockLayout = new QHBoxLayout(block);
        blockLayout->setContentsMargins(0, 0, 0, 0);
        blockLayout->setSpacing(7);
        blockLayout->setAlignment(Qt::AlignCenter);

        QLabel* lbl = new QLabel(label);
        lbl->setStyleSheet(
            "QLabel { "
            "  font-size: 15px; "
            "  font-weight: bold; "
            "  color: #333; "
            "}"
        );

        blockLayout->addWidget(lbl);
        blockLayout->addWidget(edit);

        return block;
    };

    inputLayout->addWidget(createInputBlock(QStringLiteral("Celsius (°C):"), celsiusEdit));
    inputLayout->addWidget(createInputBlock(QStringLiteral("Fahrenheit (°F):"), fahrenheitEdit));
    inputLayout->addWidget(createInputBlock(QStringLiteral("Kelvin (K):"), kelvinEdit));

    mainLayout->addLayout(inputLayout);

    // Подключение сигналов (новый синтаксис Qt5/Qt6 — указатели на методы)
    connect(celsiusEdit, &QLineEdit::textChanged, this, &MainWindow::onCelsiusChanged);
    connect(fahrenheitEdit, &QLineEdit::textChanged, this, &MainWindow::onFahrenheitChanged);
    connect(kelvinEdit, &QLineEdit::textChanged, this, &MainWindow::onKelvinChanged);
}

// ==================== Вспомогательные методы ====================

void MainWindow::setFieldText(QLineEdit* edit, const QString& text) {
    // Программная установка текста не должна запускать другие слоты textChanged
    const bool wasBlocked = edit->blockSignals(true);
    edit->setText(text);
    edit->blockSignals(wasBlocked);
}

bool MainWindow::validateAndReport(const QString& text, double& value,
                                   const QString& scale) {
    const Validator::Result result = Validator::checkTemperature(text, value, scale);

    // Пустое поле и корректный ввод — ошибок нет, ничего не показываем
    if (result == Validator::Result::Valid || result == Validator::Result::Empty) {
        return result == Validator::Result::Valid;
    }

    // Показываем модальное окно с понятным сообщением об ошибке
    QMessageBox::warning(this, QStringLiteral("Ошибка ввода"),
                         Validator::errorMessage(result, scale));
    return false;
}

// ==================== Логика конвертации ====================

void MainWindow::updateFromScale(double value, const QString& scale) {
    // Создаём объект в своей шкале через интерфейс (unique_ptr — без утечек)
    if (scale == QLatin1String("Celsius")) {
        currentTemp = std::make_unique<Celsius>(value);
    } else if (scale == QLatin1String("Fahrenheit")) {
        currentTemp = std::make_unique<Fahrenheit>(value);
    } else if (scale == QLatin1String("Kelvin")) {
        currentTemp = std::make_unique<Kelvin>(value);
    } else {
        return; // Неизвестная шкала
    }

    // Заполняем все поля, кроме редактируемого (с блокировкой сигналов)
    if (scale != QLatin1String("Celsius")) {
        setFieldText(celsiusEdit,
                     QString::number(currentTemp->toCelsius(), 'f', kDisplayPrecision));
    }
    if (scale != QLatin1String("Fahrenheit")) {
        setFieldText(fahrenheitEdit,
                     QString::number(currentTemp->toFahrenheit(), 'f', kDisplayPrecision));
    }
    if (scale != QLatin1String("Kelvin")) {
        setFieldText(kelvinEdit,
                     QString::number(currentTemp->toKelvin(), 'f', kDisplayPrecision));
    }
}

// ==================== Слоты обработки ввода ====================

void MainWindow::onCelsiusChanged(const QString& text) {
    // Защита от рекурсии при программном обновлении полей
    if (isUpdating) return;

    double value = 0.0;

    // Пустое поле — сброс остальных полей и одежды
    if (text.trimmed().isEmpty()) {
        isUpdating = true;
        setFieldText(fahrenheitEdit, QString());
        setFieldText(kelvinEdit, QString());
        currentTemp.reset();
        updateEquipmentSlots(0.0);
        isUpdating = false;
        return;
    }

    // Валидация: число и не ниже абсолютного нуля.
    // При ошибке показываем QMessageBox с понятным сообщением
    if (!validateAndReport(text, value, QStringLiteral("Celsius"))) {
        return; // Некорректный ввод игнорируем, старые значения остаются
    }

    isUpdating = true;
    updateFromScale(value, QStringLiteral("Celsius"));
    updateEquipmentSlots(value);
    isUpdating = false;
}

void MainWindow::onFahrenheitChanged(const QString& text) {
    if (isUpdating) return;

    double value = 0.0;

    if (text.trimmed().isEmpty()) {
        isUpdating = true;
        setFieldText(celsiusEdit, QString());
        setFieldText(kelvinEdit, QString());
        currentTemp.reset();
        updateEquipmentSlots(0.0);
        isUpdating = false;
        return;
    }

    // Валидация с выводом сообщения об ошибке при некорректном вводе
    if (!validateAndReport(text, value, QStringLiteral("Fahrenheit"))) {
        return;
    }

    isUpdating = true;
    updateFromScale(value, QStringLiteral("Fahrenheit"));
    // Одежда подбирается по Цельсию — переводим через бизнес-логику
    updateEquipmentSlots(Converter::fahrenheitToCelsius(value));
    isUpdating = false;
}

void MainWindow::onKelvinChanged(const QString& text) {
    if (isUpdating) return;

    double value = 0.0;

    if (text.trimmed().isEmpty()) {
        isUpdating = true;
        setFieldText(celsiusEdit, QString());
        setFieldText(fahrenheitEdit, QString());
        currentTemp.reset();
        updateEquipmentSlots(0.0);
        isUpdating = false;
        return;
    }

    // Валидация с выводом сообщения об ошибке при некорректном вводе
    if (!validateAndReport(text, value, QStringLiteral("Kelvin"))) {
        return;
    }

    isUpdating = true;
    updateFromScale(value, QStringLiteral("Kelvin"));
    updateEquipmentSlots(Converter::kelvinToCelsius(value));
    isUpdating = false;
}

// ==================== Одежда и визуализация ====================

void MainWindow::updateEquipmentSlots(double celsius) {
    // Сбрасываем все слоты экипировки
    const QList<QLabel*> slotLabels = { headSlot, bodySlot, legsSlot, feetSlot, accessorySlot };
    for (QLabel* slotLabel : slotLabels) {
        slotLabel->clear();
        slotLabel->setToolTip(QString());
    }
    equippedItems.clear();

    // Обновляем текстовое описание температуры
    tempDescriptionLabel->setText(ClothingManager::getTemperatureDescription(celsius));

    // Получаем рекомендованную одежду, отсортированную по приоритету слотов
    const QList<ClothingItem> recommended = clothingManager.getRecommendedClothing(celsius);

    // Занимаем каждый слот первым подходящим предметом (без дублирования кода)
    QMap<QString, QLabel*> slotWidgets = {
        {QStringLiteral("head"),      headSlot},
        {QStringLiteral("body"),      bodySlot},
        {QStringLiteral("legs"),      legsSlot},
        {QStringLiteral("feet"),      feetSlot},
        {QStringLiteral("accessory"), accessorySlot},
    };

    for (const ClothingItem& item : recommended) {
        if (equippedItems.contains(item.slot)) continue; // Слот уже занят

        QLabel* slotLabel = slotWidgets.value(item.slot, nullptr);
        if (!slotLabel) continue; // Неизвестный слот в JSON

        slotLabel->setPixmap(item.pixmap.scaled(70, 70, Qt::KeepAspectRatio,
                                                Qt::SmoothTransformation));
        slotLabel->setToolTip(item.name);
        equippedItems[item.slot] = item;
    }

    // Перерисовываем кота с надетой одеждой
    updateCatImage();
}

void MainWindow::updateCatImage() {
    QPixmap basePixmap(QStringLiteral(":/resources/kot_pusheen2.png"));
    if (basePixmap.isNull()) return;

    QPixmap result = basePixmap.scaled(280, 330, Qt::KeepAspectRatio,
                                       Qt::SmoothTransformation);
    QPainter painter(&result);

    // Порядок отрисовки: от нижних слоёв к верхним
    const QStringList drawOrder = {QStringLiteral("feet"), QStringLiteral("legs"),
                                   QStringLiteral("body"), QStringLiteral("accessory"),
                                   QStringLiteral("head")};

    for (const QString& slot : drawOrder) {
        if (!equippedItems.contains(slot)) continue;

        const QPixmap clothingPixmap = equippedItems[slot].pixmap;
        if (clothingPixmap.isNull()) continue;

        // Прозрачные PNG-накладки совпадают по холсту с базовым изображением кота,
        // поэтому растягиваем их до размера результата и рисуем в (0, 0)
        QPixmap scaled = clothingPixmap.scaled(result.size(),
                                               Qt::IgnoreAspectRatio,
                                               Qt::SmoothTransformation);
        painter.drawPixmap(0, 0, scaled);
    }

    painter.end();
    catLabel->setPixmap(result);
}
