@echo off
echo Сборка проекта...
g++ src/main.cpp src/labs.cpp -o oop_labs.exe
if %errorlevel% neq 0 (
    echo Ошибка при сборке!
) else (
    echo Сборка успешно завершена! Запустите oop_labs.exe
)
pause