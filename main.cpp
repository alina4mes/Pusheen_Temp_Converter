#include <QApplication>

#include "mainwindow.h"

/**
 * Точка входа приложения: создаёт QApplication и главное окно.
 * Вся остальная логика вынесена в модули:
 *   - mainwindow.*  — UI, сигналы/слоты
 *   - converter.*   — бизнес-логика конвертации температур
 *   - validator.*   — валидация пользовательского ввода
 *   - clothing.*    — каталог одежды и подбор рекомендаций
 */
int main(int argc, char* argv[]) {
    QApplication app(argc, argv);

    MainWindow window;
    window.show();

    return app.exec();
}
