# Сборка и запуск из командной строки

Из корня репозитория.

## C++ (ЛР 2–5): g++ с поддержкой C++17

```
g++ -std=c++17 -g *.cpp -o main
./main
```

В Windows: `.\main.exe` (PowerShell) или `main.exe` (cmd).

## Java (ЛР 3–7): JDK 21

```
javac -d out src/combat/*.java
java -cp out combat.Main
```

Программа запускает демонстрацию ЛР 7 «Контейнеры, алгоритмы и лямбда-функции» — только её, без аргументов.
