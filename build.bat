@echo off
chcp 65001 > nul

:: 1. Очищаем старую папку build, если она существует
if exist build (
    echo === Удаление старой папки build ===
    rmdir /s /q build
)

:: 2. Создаем чистую папку build
mkdir build

:: 3. Переходим в созданную папку
cd build

:: 4. Запускаем конфигурацию CMake (ищет CMakeLists.txt на уровень выше)
echo === Конфигурация проекта ===
cmake .. -G "Visual Studio 18 2026" -A x64
if %errorlevel% neq 0 (
    echo [ОШИБКА] Не удалось сконфигурировать проект!
    pause
    exit /b %errorlevel%
)

:: 5. Запускаем сборку (компиляцию) проекта
echo === Сборка проекта ===
cmake --build . --config Release
if %errorlevel% neq 0 (
    echo [ОШИБКА] Ошибка во время сборки!
    pause
    exit /b %errorlevel%
)

echo === Сборка успешно завершена! ===
pause
