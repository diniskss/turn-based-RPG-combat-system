# Сборка и запуск из командной строки

Из корня репозитория.

## C++ (ЛР 2–7): g++ с поддержкой C++20

```
g++ -std=c++20 -g *.cpp -o main
./main
```

Программа запускает демонстрацию ЛР 7 «Контейнеры, алгоритмы и лямбда-функции» — только её, без аргументов.

В Windows: `.\main.exe` (PowerShell) или `main.exe` (cmd).

## Java (ЛР 3–5): JDK 21

```
javac -d out src/combat/*.java
java -cp out combat.Main
```
