# Сборка и запуск из командной строки

Из корня репозитория.

## C++ (ЛР 2–5): g++ с поддержкой C++17

```
g++ -std=c++17 -g *.cpp -o main
./main
```

В Windows: `.\main.exe` (PowerShell) или `main.exe` (cmd).

## Java (ЛР 3–5): JDK 21

```
javac -d out src/combat/*.java
java -cp out combat.Main
```

## UML-диаграммы (задание 3)

Диаграмма вариантов использования и диаграмма классов — в [`docs/diagrams/`](docs/diagrams/): исходники draw.io в `src/`, экспорт PNG в `export/`, те же диаграммы на Mermaid в `mermaid/`.
