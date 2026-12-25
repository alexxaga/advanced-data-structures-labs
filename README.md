# Углубленные структуры и алгоритмы компьютерной обработки данных

Лабораторные работы на C++.

## Список работ

- [Лабораторная № 1 — Жадные алгоритмы](lab1/)
- [Лабораторная № 2 — Алгоритм красно-чёрного дерева](lab2/)
- Лабораторная № 3 — Динамическое программирование (планируется)
- Лабораторная № 4 — Система непересекающихся множеств (планируется)

## Запуск

Необходим компилятор g++ с поддержкой C++17 и Git.

```bash
git clone https://github.com/alexxaga/advanced-data-structures-labs.git
cd advanced-data-structures-labs
```

### Лабораторная № 1

Windows (PowerShell):

```powershell
cd lab1
g++ -std=c++17 lab1.cpp -o lab1.exe
.\lab1.exe
```

Linux / macOS:

```bash
cd lab1
g++ -std=c++17 lab1.cpp -o lab1
./lab1
```

### Лабораторная № 2

Windows (PowerShell):

```powershell
cd lab2
g++ -std=c++17 lab2.cpp -o lab2.exe
.\lab2.exe
```

Запуск экспериментов и стресс-теста:

```powershell
.\lab2.exe --demo
.\lab2.exe --test
````

Linux / macOS:

```bash
cd lab2
g++ -std=c++17 lab2.cpp -o lab2
./lab2
```

Запуск экспериментов и стресс-теста:

```bash
./lab2 --demo
./lab2 --test
```

Каждый блок компиляции выполняется из корня репозитория. Если вы уже в папке другой лабораторной, сначала выполните `cd ..`.

Для остальных работ инструкции будут добавляться вместе с исходным кодом.
