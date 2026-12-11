# Сборка и запуск из командной строки

Из корня репозитория.

## C++ (ЛР 2–6): g++ с поддержкой C++20

```
g++ -std=c++20 -g *.cpp -o main
./main
```

Без аргументов запускается демонстрация ЛР 6, `./main lab5` — демонстрация ЛР 5.

В Windows: `.\main.exe` (PowerShell) или `main.exe` (cmd).

## Java (ЛР 3–5): JDK 21

```
javac -d out src/combat/*.java
java -cp out combat.Main
```
