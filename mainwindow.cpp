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
#include <QTimer>
#include <QSizePolicy>

// Конструктор

MainWindow::MainWindow(QWidget* parent) : QWidget(parent) {
    createUI();
}

// Построение интерфейса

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
    // Фиксированная ширина + перенос строк: длинные описания/ошибки
    // не растягивают окно и не сдвигают верхние виджеты
    tempDescriptionLabel->setWordWrap(true);
    tempDescriptionLabel->setFixedWidth(340);
    // Высота ограничена сверху (2 строки): смена текста не двигает соседние виджеты
    tempDescriptionLabel->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Maximum);
    tempDescriptionLabel->setMaximumHeight(95);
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

    // Подключение сигналов
    connect(celsiusEdit, &QLineEdit::textChanged, this, &MainWindow::onCelsiusChanged);
    connect(fahrenheitEdit, &QLineEdit::textChanged, this, &MainWindow::onFahrenheitChanged);
    connect(kelvinEdit, &QLineEdit::textChanged, this, &MainWindow::onKelvinChanged);
}

// Вспомогательные методы

void MainWindow::setFieldText(QLineEdit* edit, const QString& text) {
    // Программная установка текста не должна запускать другие слоты textChanged
    const bool wasBlocked = edit->blockSignals(true);
    edit->setText(text);
    edit->blockSignals(wasBlocked);
}

void MainWindow::showInputError(QLineEdit* edit, Validator::Status status,
                                const QString& scale) {
    const QString message = Validator::errorMessage(status, scale);
    if (message.isEmpty()) return; // Пустое поле / корректный ввод — не ошибка

    // Подсвечиваем поле розовым предупреждением и показываем текст ошибки
    // в описании под котом (в стиле Pusheen-темы)
    edit->setStyleSheet(
        "QLineEdit { "
        "  color: #2C2C2E; "
        "  background-color: #FFF0F5; "
        "  border: 2px solid #FF1493; "
        "  border-radius: 10px; "
        "  padding: 8px 12px; "
        "  font-size: 14px; "
        "}"
    );
    tempDescriptionLabel->setText(message);

    // Через несколько секунд возвращаем обычный стиль поля
    QTimer::singleShot(2500, edit, [edit]() {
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
    });
}

// Логика конвертации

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
                     QString::number(currentTemp->toCelsius(), 'f', 2));
    }
    if (scale != QLatin1String("Fahrenheit")) {
        setFieldText(fahrenheitEdit,
                     QString::number(currentTemp->toFahrenheit(), 'f', 2));
    }
    if (scale != QLatin1String("Kelvin")) {
        setFieldText(kelvinEdit,
                     QString::number(currentTemp->toKelvin(), 'f', 2));
    }
}

// Слоты обработки ввода

void MainWindow::onCelsiusChanged(const QString& text) {
    // Защита от рекурсии при программном обновлении полей
    if (isUpdating) return;

    double value = 0.0;

    // Пустое поле — сброс остальных полей и одежды
    if (text.trimmed().isEmpty()) {
        isUpdating = true;
        setFieldText(fahrenheitEdit, QString());
        setFieldText(kelvinEdit, QString());
        currentTemp = nullptr;
        // Сброс слотов
        headSlot->clear();
        bodySlot->clear();
        legsSlot->clear();
        feetSlot->clear();
        accessorySlot->clear();
        equippedItems.clear();
        tempDescriptionLabel->setText(QStringLiteral("Enter temperature to dress the cat!"));
        updateCatImage();

        isUpdating = false;
        return;
    }

    // Валидация: число и не ниже абсолютного нуля
    const Validator::Status status =
        Validator::checkTemperature(text, value, QStringLiteral("Celsius"));
    if (status != Validator::Status::Valid) {
        // Некорректный ввод: показываем сообщение на английском,
        // старые значения остаются
        showInputError(celsiusEdit, status, QStringLiteral("Celsius"));
        return;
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
        currentTemp = nullptr;
        // Сброс слотов
        headSlot->clear();
        bodySlot->clear();
        legsSlot->clear();
        feetSlot->clear();
        accessorySlot->clear();
        equippedItems.clear();
        tempDescriptionLabel->setText(QStringLiteral("Enter temperature to dress the cat!"));
        updateCatImage();

        isUpdating = false;
        return;
    }

    const Validator::Status status =
        Validator::checkTemperature(text, value, QStringLiteral("Fahrenheit"));
    if (status != Validator::Status::Valid) {
        showInputError(fahrenheitEdit, status, QStringLiteral("Fahrenheit"));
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
        currentTemp = nullptr;
        // Сброс слотов
        headSlot->clear();
        bodySlot->clear();
        legsSlot->clear();
        feetSlot->clear();
        accessorySlot->clear();
        equippedItems.clear();
        tempDescriptionLabel->setText(QStringLiteral("Enter temperature to dress the cat!"));
        updateCatImage();

        isUpdating = false;
        return;
    }

    const Validator::Status status =
        Validator::checkTemperature(text, value, QStringLiteral("Kelvin"));
    if (status != Validator::Status::Valid) {
        showInputError(kelvinEdit, status, QStringLiteral("Kelvin"));
        return;
    }

    isUpdating = true;
    updateFromScale(value, QStringLiteral("Kelvin"));
    updateEquipmentSlots(Converter::kelvinToCelsius(value));
    isUpdating = false;
}

// Одежда и визуализация

void MainWindow::updateEquipmentSlots(double celsius) {
    headSlot->clear();
    bodySlot->clear();
    legsSlot->clear();
    feetSlot->clear();
    accessorySlot->clear();
    equippedItems.clear();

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
        slotLabel->setToolTip(item.description);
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