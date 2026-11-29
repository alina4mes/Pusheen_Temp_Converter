#include <QApplication>
#include <QVBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QFont>
#include <QPixmap>
#include <QPainter>
#include <QPalette>
#include <QCoreApplication>
#include <QFile>
#include <QJsonObject>
#include <QJsonArray>
#include <QMessageBox>
#include <algorithm>

// ==================== 1. АБСТРАКТНЫЙ КЛАСС (ИНТЕРФЕЙС) ====================

class ITemperature {
public:
    virtual ~ITemperature() = default;

    virtual double GetValue() const = 0;
    virtual double ToCelsius() const = 0;
    virtual double ToFahrenheit() const = 0;
    virtual double ToKelvin() const = 0;
    virtual QString GetUnitName() const = 0;
};


// ==================== 2. КЛАССЫ-НАСЛЕДНИКИ ====================

class Celsius : public ITemperature {
    double value;
public:
    explicit Celsius(double v) : value(v) {}

    double GetValue() const override { return value; }
    QString GetUnitName() const override { return "Celsius"; }

    double ToCelsius() const override { return value; }
    double ToFahrenheit() const override { return value * 9.0 / 5.0 + 32.0; }
    double ToKelvin() const override { return value + 273.15; }
};

class Fahrenheit : public ITemperature {
    double value;
public:
    explicit Fahrenheit(double v) : value(v) {}

    double GetValue() const override { return value; }
    QString GetUnitName() const override { return "Fahrenheit"; }

    double ToCelsius() const override { return (value - 32.0) * 5.0 / 9.0; }
    double ToFahrenheit() const override { return value; }
    double ToKelvin() const override { return (value - 32.0) * 5.0 / 9.0 + 273.15; }
};

class Kelvin : public ITemperature {
    double value;
public:
    explicit Kelvin(double v) : value(v) {}

    double GetValue() const override { return value; }
    QString GetUnitName() const override { return "Kelvin"; }

    double ToCelsius() const override { return value - 273.15; }
    double ToFahrenheit() const override { return (value - 273.15) * 9.0 / 5.0 + 32.0; }
    double ToKelvin() const override { return value; }
};


// ==================== 3. СТРУКТУРА ОДЕЖДЫ ====================

struct ClothingItem {
    QString id;
    QString name;
    QString nameEn;
    QString category;
    double minTemp;
    double maxTemp;
    QString imagePath;
    QString slot;  // body, legs, head, accessory, feet
    QString description;
    QPixmap pixmap;

    bool isSuitableForTemp(double celsius) const {
        return celsius >= minTemp && celsius <= maxTemp;
    }
};


// ==================== 4. МЕНЕДЖЕР ОДЕЖДЫ ====================

class ClothingManager {
private:
    QList<ClothingItem> allClothing;
public:
    bool loadFromFile(const QString& filePath) {
        QFile file(filePath);
        if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
            return false;
        }

        QByteArray jsonData = file.readAll();
        QJsonDocument doc = QJsonDocument::fromJson(jsonData);

        if (doc.isNull()) {
            return false;
        }

        QJsonObject root = doc.object();
        QJsonArray clothingArray = root["clothing"].toArray();

        for (const QJsonValue& value : clothingArray) {
            QJsonObject obj = value.toObject();

            ClothingItem item;
            item.id = obj["id"].toString();
            item.name = obj["name"].toString();
            item.nameEn = obj["nameEn"].toString();
            item.category = obj["category"].toString();
            item.minTemp = obj["minTemp"].toDouble();
            item.maxTemp = obj["maxTemp"].toDouble();
            item.imagePath = obj["image"].toString();
            item.slot = obj["slot"].toString();
            item.description = obj["description"].toString();

            // Загружаем изображение
            item.pixmap = QPixmap(item.imagePath);

            allClothing.append(item);
        }

        file.close();
        return true;
    }

    QList<ClothingItem> getRecommendedClothing(double celsius) {
        QList<ClothingItem> recommended;

        // Ищем одежду для текущей температурной категории
        for (const ClothingItem& item : allClothing) {
            if (item.isSuitableForTemp(celsius)) {
                recommended.append(item);
            }
        }

        // Сортируем по приоритету слотов
        std::sort(recommended.begin(), recommended.end(),
            [](const ClothingItem& a, const ClothingItem& b) {
                // Приоритет: feet < legs < body <  accessory < head
                auto getPriority = [](const QString& slot) {
                    if (slot == "feet") return 1;
                    if (slot == "legs") return 2;
                    if (slot == "body") return 3;
                    if (slot == "accessory") return 4;
                    if (slot == "head") return 5;
                    return 6;
                };
                return getPriority(a.slot) < getPriority(b.slot);
            });

        return recommended;
    }

    QString getTemperatureDescription(double celsius) {
        if (celsius < 0) return "Очень холодно";
        if (celsius < 10) return "Холодно";
        if (celsius < 18) return "Прохладно";
        if (celsius < 25) return "Тепло";
        if (celsius < 35) return "Жарко";
        return "Очень жарко ";
    }

    QList<ClothingItem> getAllClothing() const {
        return allClothing;
    }
};

// ==================== 5. ВИЗУАЛИЗАТОР КОТА С ОДЕЖДОЙ ====================

class CatVisualizer : public QLabel {
private:
    QPixmap baseCatPixmap;
    QList<QPixmap> clothingPixmaps;

public:
    CatVisualizer(QWidget* parent = nullptr) : QLabel(parent) {
        setFixedSize(350, 400);
        setAlignment(Qt::AlignCenter);

        baseCatPixmap = QPixmap(":/resources/kot_pusheen2.png");
        updateDisplay();
    }

    void clearClothing() {
        clothingPixmaps.clear();
        updateDisplay();
    }

    void addClothing(const QPixmap& clothingPixmap) {
        if (!clothingPixmap.isNull()) {
            QPixmap scaled = clothingPixmap.scaled(
                Qt::KeepAspectRatio,
                Qt::SmoothTransformation
            );
            clothingPixmaps.append(scaled);
            updateDisplay();
        }
    }

    void updateDisplay() {
        if (baseCatPixmap.isNull()) {
            setText("Cat image not found");
            return;
        }
        // Начинаем с кота
        QPixmap result = baseCatPixmap.scaled(300, 350,
                                               Qt::KeepAspectRatio,
                                               Qt::SmoothTransformation);

        // Накладываем одежду ПОВЕРХ (они уже на своих местах)
        QPainter painter(&result);
        for (const QPixmap& clothing : clothingPixmaps) {
            QPixmap scaledClothing = clothing.scaled(result.size(),
                                                      Qt::KeepAspectRatio,
                                                      Qt::SmoothTransformation);
            painter.drawPixmap(0, 0, scaledClothing); // Просто (0, 0)!
        }
        painter.end();

        setPixmap(result);
    }
};

// ==================== 6. КЛАСС ОКНА (MainWindow) ====================

class MainWindow : public QWidget {
    Q_OBJECT

private:
    QLineEdit* celsiusEdit;
    QLineEdit* fahrenheitEdit;
    QLineEdit* kelvinEdit;

    ITemperature* currentTemp = nullptr;
    ClothingManager clothingManager;

    // Слоты для одежды
    QLabel* headSlot;
    QLabel* bodySlot;
    QLabel* legsSlot;
    QLabel* feetSlot;
    QLabel* accessorySlot;

    // Лейбл с котом
    QLabel* catLabel;
    QLabel* tempDescriptionLabel;

    // Текущая одежда в слотах
    QMap<QString, ClothingItem> equippedItems;

    QLineEdit* createStyledLineEdit() {
        QLineEdit* edit = new QLineEdit();
        edit->setPlaceholderText("Enter the temperature...");
        edit->setFixedWidth(160);
        edit->setFixedHeight(45);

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

    // Создание слота для одежды
    QLabel* createEquipmentSlot(const QString& slotName) {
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

    void createUI() {
        setWindowTitle("Temperature Converter & Clothing Advisor");
        setFixedSize(900, 600);
        setStyleSheet("QWidget { background-color: #FFE7ED; }");

        // Загружаем одежду
        QString clothingFile = ":/resources/clothing.json";
        if (!clothingManager.loadFromFile(clothingFile)) {
            QMessageBox::warning(this, "Warning", "Could not load clothing file!");
        }

        // Главный layout
        QVBoxLayout* mainLayout = new QVBoxLayout(this);
        mainLayout->setSpacing(20);
        mainLayout->setContentsMargins(30, 30, 30, 30);

        // Заголовок
        QLabel* titleLabel = new QLabel("Temperature Converter & Clothing Advisor");
        titleLabel->setAlignment(Qt::AlignCenter);
        QFont titleFont = titleLabel->font();
        titleFont.setPointSize(24);
        titleFont.setBold(true);
        titleLabel->setFont(titleFont);
        titleLabel->setStyleSheet("color: #D81B60;");
        mainLayout->addWidget(titleLabel);

        // Центральная часть: слоты + кот + слоты
        QHBoxLayout* centerLayout = new QHBoxLayout();
        centerLayout->setSpacing(30);
        centerLayout->setAlignment(Qt::AlignCenter);

        // === ЛЕВЫЕ СЛОТЫ ===
        QVBoxLayout* leftSlotsLayout = new QVBoxLayout();
        leftSlotsLayout->setSpacing(20);
        leftSlotsLayout->setAlignment(Qt::AlignVCenter);

        headSlot = createEquipmentSlot("Head");
        leftSlotsLayout->addWidget(headSlot);

        bodySlot = createEquipmentSlot("Body");
        leftSlotsLayout->addWidget(bodySlot);

        feetSlot = createEquipmentSlot("Feet");
        leftSlotsLayout->addWidget(feetSlot);

        centerLayout->addLayout(leftSlotsLayout);

        // === ЦЕНТР: КОТ ===
        QVBoxLayout* centerCatLayout = new QVBoxLayout();
        centerCatLayout->setAlignment(Qt::AlignCenter);

        catLabel = new QLabel();
        catLabel->setFixedSize(300, 350);
        catLabel->setAlignment(Qt::AlignCenter);

        QPixmap catPixmap(":/resources/kot_pusheen2.png");
        if (!catPixmap.isNull()) {
            catLabel->setPixmap(catPixmap.scaled(280, 330, Qt::KeepAspectRatio, Qt::SmoothTransformation));
        }

        centerCatLayout->addWidget(catLabel);

        // Описание температуры
        tempDescriptionLabel = new QLabel("Enter temperature to dress the cat!");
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

        accessorySlot = createEquipmentSlot("Accessory");
        rightSlotsLayout->addWidget(accessorySlot);

        legsSlot = createEquipmentSlot("Legs");
        rightSlotsLayout->addWidget(legsSlot);

        // Пустой слот для баланса
        QLabel* emptySlot = new QLabel();
        emptySlot->setFixedSize(80, 80);
        rightSlotsLayout->addWidget(emptySlot);

        centerLayout->addLayout(rightSlotsLayout);

        mainLayout->addLayout(centerLayout);

        // === ПОЛЯ ВВОДА ТЕМПЕРАТУРЫ ===

        // СНАЧАЛА создаём поля
        celsiusEdit = createStyledLineEdit();
        fahrenheitEdit = createStyledLineEdit();
        kelvinEdit = createStyledLineEdit();

        // ПОТОМ лямбда и layout
        QHBoxLayout* inputLayout = new QHBoxLayout();
        inputLayout->setAlignment(Qt::AlignCenter);
        inputLayout->setSpacing(10);
        inputLayout->setContentsMargins(20, 10, 20, 10);

        auto createInputBlock = [&](const QString& label, QLineEdit* edit) {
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

        inputLayout->addWidget(createInputBlock("Celsius (°C):", celsiusEdit));
        inputLayout->addWidget(createInputBlock("Fahrenheit (°F):", fahrenheitEdit));
        inputLayout->addWidget(createInputBlock("Kelvin (K):", kelvinEdit));

        mainLayout->addLayout(inputLayout);

        // Подключение сигналов
        connect(celsiusEdit, &QLineEdit::textChanged, this, &MainWindow::onCelsiusChanged);
        connect(fahrenheitEdit, &QLineEdit::textChanged, this, &MainWindow::onFahrenheitChanged);
        connect(kelvinEdit, &QLineEdit::textChanged, this, &MainWindow::onKelvinChanged);
    }

    // Обновление слотов одежды
    void updateEquipmentSlots(double celsius) {
        // Очищаем все слоты
        headSlot->clear();
        headSlot->setToolTip("");
        bodySlot->clear();
        bodySlot->setToolTip("");
        legsSlot->clear();
        legsSlot->setToolTip("");
        feetSlot->clear();
        feetSlot->setToolTip("");
        accessorySlot->clear();
        accessorySlot->setToolTip("");
        equippedItems.clear();

        // Обновляем описание температуры
        tempDescriptionLabel->setText(clothingManager.getTemperatureDescription(celsius));

        // Получаем рекомендации
        QList<ClothingItem> recommended = clothingManager.getRecommendedClothing(celsius);

        // Распределяем по слотам
        for (const ClothingItem& item : recommended) {
            if (equippedItems.contains(item.slot)) continue;  // Слот уже занят

            if (item.slot == "head" && headSlot->pixmap().isNull()) {
                headSlot->setPixmap(item.pixmap.scaled(70, 70, Qt::KeepAspectRatio, Qt::SmoothTransformation));
                headSlot->setToolTip(item.name);
                equippedItems["head"] = item;
            }
            else if (item.slot == "body" && bodySlot->pixmap().isNull()) {
                bodySlot->setPixmap(item.pixmap.scaled(70, 70, Qt::KeepAspectRatio, Qt::SmoothTransformation));
                bodySlot->setToolTip(item.name);
                equippedItems["body"] = item;
            }
            else if (item.slot == "legs" && legsSlot->pixmap().isNull()) {
                legsSlot->setPixmap(item.pixmap.scaled(70, 70, Qt::KeepAspectRatio, Qt::SmoothTransformation));
                legsSlot->setToolTip(item.name);
                equippedItems["legs"] = item;
            }
            else if (item.slot == "feet" && feetSlot->pixmap().isNull()) {
                feetSlot->setPixmap(item.pixmap.scaled(70, 70, Qt::KeepAspectRatio, Qt::SmoothTransformation));
                feetSlot->setToolTip(item.name);
                equippedItems["feet"] = item;
            }
            else if (item.slot == "accessory" && accessorySlot->pixmap().isNull()) {
                accessorySlot->setPixmap(item.pixmap.scaled(70, 70, Qt::KeepAspectRatio, Qt::SmoothTransformation));
                accessorySlot->setToolTip(item.name);
                equippedItems["accessory"] = item;
            }
        }

        // Обновляем изображение кота с одеждой
        updateCatImage();
    }

    // Обновление изображения кота с надетой одеждой
    void updateCatImage() {
        QPixmap catPixmap(":/resources/kot_pusheen2.png");
        if (catPixmap.isNull()) return;

        QPixmap result = catPixmap.scaled(280, 330, Qt::KeepAspectRatio, Qt::SmoothTransformation);
        QPainter painter(&result);

        // Накладываем одежду в правильном порядке (от нижнего слоя к верхнему)
        QStringList drawOrder = {"feet", "legs", "body", "accessory", "head"};

        for (const QString& slot : drawOrder) {
            if (equippedItems.contains(slot)) {
                QPixmap clothingPixmap = equippedItems[slot].pixmap;
                if (!clothingPixmap.isNull()) {
                    QPixmap scaled = clothingPixmap.scaled(result.size(),
                                                            Qt::KeepAspectRatio,
                                                            Qt::SmoothTransformation);
                    painter.drawPixmap(0, 0, scaled);
                }
            }
        }

        painter.end();
        catLabel->setPixmap(result);
    }

private slots:
    void onCelsiusChanged(const QString& text) {
        if (text.isEmpty()) {
            fahrenheitEdit->clear();
            kelvinEdit->clear();
            updateEquipmentSlots(0);
            return;
        }
        bool ok;
        double val = text.toDouble(&ok);
        if (ok) {
            updateFromCelsius(val);
            updateEquipmentSlots(val);
        }
    }

    void onFahrenheitChanged(const QString& text) {
        if (text.isEmpty()) {
            celsiusEdit->clear();
            kelvinEdit->clear();
            return;
        }
        bool ok;
        double val = text.toDouble(&ok);
        if (ok) {
            updateFromFahrenheit(val);
            updateEquipmentSlots((val - 32.0) * 5.0 / 9.0);
        }
    }

    void onKelvinChanged(const QString& text) {
        if (text.isEmpty()) {
            celsiusEdit->clear();
            fahrenheitEdit->clear();
            return;
        }
        bool ok;
        double val = text.toDouble(&ok);
        if (ok) {
            updateFromKelvin(val);
            updateEquipmentSlots(val - 273.15);
        }
    }

    void updateFromCelsius(double val) {
        if (currentTemp) delete currentTemp;
        currentTemp = new Celsius(val);

        fahrenheitEdit->blockSignals(true);
        kelvinEdit->blockSignals(true);

        fahrenheitEdit->setText(QString::number(currentTemp->ToFahrenheit(), 'f', 2));
        kelvinEdit->setText(QString::number(currentTemp->ToKelvin(), 'f', 2));

        fahrenheitEdit->blockSignals(false);
        kelvinEdit->blockSignals(false);
    }

    void updateFromFahrenheit(double val) {
        if (currentTemp) delete currentTemp;
        currentTemp = new Fahrenheit(val);

        celsiusEdit->blockSignals(true);
        kelvinEdit->blockSignals(true);

        celsiusEdit->setText(QString::number(currentTemp->ToCelsius(), 'f', 2));
        kelvinEdit->setText(QString::number(currentTemp->ToKelvin(), 'f', 2));

        celsiusEdit->blockSignals(false);
        kelvinEdit->blockSignals(false);
    }

    void updateFromKelvin(double val) {
        if (currentTemp) delete currentTemp;
        currentTemp = new Kelvin(val);

        celsiusEdit->blockSignals(true);
        fahrenheitEdit->blockSignals(true);

        celsiusEdit->setText(QString::number(currentTemp->ToCelsius(), 'f', 2));
        fahrenheitEdit->setText(QString::number(currentTemp->ToFahrenheit(), 'f', 2));

        celsiusEdit->blockSignals(false);
        fahrenheitEdit->blockSignals(false);
    }

public:
    explicit MainWindow(QWidget* parent = nullptr) : QWidget(parent) {
        createUI();
    }

    ~MainWindow() override {
        if (currentTemp) delete currentTemp;
    }
};

// ==================== ТОЧКА ВХОДА ====================

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);

    MainWindow window;
    window.show();

    return app.exec();
}
#include "main.moc"