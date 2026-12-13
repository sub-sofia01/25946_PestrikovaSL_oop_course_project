# Electronic Gradebook (Электронный журнал успеваемости)

Десктопное приложение на C++/Qt для учёта успеваемости студентов. Позволяет вести электронный журнал: добавлять студентов, преподавателей, группы и предметы, выставлять оценки различных типов (экзамен, зачёт, лабораторная, курсовая работа), генерировать отчёты по студентам, группам и предметам.

Данные хранятся в базе данных SQLite. Архитектура проекта построена на принципах ООП с использованием паттернов **Factory**, **Service**, **Facade** и **MVC**.

---

## Основные возможности

- Добавление, редактирование и удаление студентов, преподавателей, групп и предметов
- Выставление оценок четырёх типов: экзамен, зачёт, лабораторная работа, курсовая работа
- Автоматический расчёт среднего балла студента
- Генерация отчётов по студенту, группе и предмету
- Сохранение и загрузка данных в базе данных SQLite
- Поиск должников и неуспевающих студентов

---

## Стек технологий

| Компонент | Технология |
|-----------|-----------|
| Язык | C++17 |
| GUI-фреймворк | Qt 6.12.1 |
| База данных | SQLite (Qt Sql) |
| Система сборки | CMake 3.16+ |
| Компилятор | MinGW-w64 15.1.0 |
| Тестирование | Google Test 1.14.0 (100 тестов) |
| Документация | Doxygen |
| Покрытие кода | gcov + gcovr (~80% бизнес-логики) |

---

## Структура проекта

```text
Journal/
├── CMakeLists.txt              # Конфигурация сборки
├── Doxyfile                    # Конфигурация Doxygen
├── main.cpp                    # Точка входа
├── mainwindow.cpp/h             # Главное окно приложения
├── lib/                         # Бизнес-логика
│   ├── person.cpp/h             # Базовый класс Person
│   ├── student.cpp/h            # Студент
│   ├── teacher.cpp/h            # Преподаватель
│   ├── group.cpp/h              # Группа
│   ├── subject.cpp/h            # Предмет
│   ├── grade.cpp/h              # Базовый класс Grade
│   ├── exam_grade.cpp/h         # Оценка за экзамен
│   ├── test_grade.cpp/h         # Зачёт
│   ├── lab_grade.cpp/h          # Лабораторная работа
│   ├── coursework_grade.cpp/h   # Курсовая работа
│   ├── report.cpp/h             # Базовый класс отчёта
│   ├── student_report.cpp/h     # Отчёт по студенту
│   ├── group_report.cpp/h       # Отчёт по группе
│   ├── subject_report.cpp/h     # Отчёт по предмету
│   ├── database_manager.cpp/h   # Работа с SQLite
│   ├── data_storage.cpp/h       # Хранилище в памяти
│   ├── grade_factory.cpp/h      # Фабрика оценок
│   ├── grade_service.cpp/h      # Сервис оценок
│   ├── report_service.cpp/h     # Сервис отчётов
│   ├── journal.cpp/h            # Фасад приложения
│   └── *_dialog.cpp/h           # Диалоги UI
└── tests/                       # Юнит-тесты (Google Test)
├── test_main.cpp
├── test_student.cpp
├── test_group.cpp
├── test_subject.cpp
├── test_grade.cpp
├── test_journal.cpp
├── test_grade_service.cpp
├── test_report_service.cpp
├── test_student_report.cpp
├── test_group_report.cpp
└── test_subject_report.cpp

```
---

## Правила сборки

### Требования

- **Qt 6.12.1** (MinGW 64-bit) — [qt.io](https://www.qt.io/download)
- **CMake 3.16+** — входит в состав Qt или [cmake.org](https://cmake.org/download/)
- **Python 3.10+** — [python.org](https://www.python.org/downloads/) (для gcovr)
- **Doxygen 1.9+** — [doxygen.nl](https://www.doxygen.nl/download.html) (для документации)

### Сборка через Qt Creator

1. Открыть Qt Creator → **File → Open Project**
2. Выбрать файл `CMakeLists.txt` в корне проекта
3. Выбрать Kit: **Desktop Qt 6.12.1 MinGW 64-bit**
4. Нажать **Configure Project**
5. Выбрать **Build → Rebuild All** (`Ctrl+Shift+B`)

Исполняемый файл `Journal.exe` появится в папке `build/Desktop_Qt_6_12_1_MinGW_64_bit_Debug/`.

### Сборка через командную строку

Открыть терминал **Qt 6.12.1 (MinGW 64-bit)** из меню «Пуск»:

```cmd
cd Journal
mkdir build && cd build
cmake .. -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Debug
cmake --build .
```
Примечание: при сборке через командную строку файлы сборки создаются прямо в папке build/. При сборке через Qt Creator они создаются во вложенной папке build/Desktop_Qt_6_12_1_MinGW_64_bit_Debug/.

### Параметры сборки

- `CMAKE_BUILD_TYPE` (по умолчанию `Debug`): `Debug` или `Release`
- `BUILD_TESTS` (по умолчанию `OFF`): включает сборку юнит-тестов

**Сборка с тестами:**

```cmd
cmake .. -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Debug -DBUILD_TESTS=ON
```

## Запуск

### Через Qt Creator

Выбрать цель **Journal** и нажать **Run** (`Ctrl+R`).

### Через командную строку

**При сборке через командную строку:**
```cmd
cd build
.\Journal.exe
```

**При сборке через Qt Creator:**
```cmd
cd build\Desktop_Qt_6_12_1_MinGW_64_bit_Debug
.\Journal.exe
```

**Важно:** запускать приложение через терминал **Qt 6.12.1 (MinGW 64-bit)** — он содержит пути к DLL Qt в `PATH`.

При первом запуске автоматически создаётся файл базы данных `journal.db` в формате SQLite.

## Тестирование

Проект покрыт **100 юнит-тестами** (15 наборов), охватывающими все основные классы бизнес-логики.

### Запуск тестов

1. Включить сборку тестов: добавить `-DBUILD_TESTS=ON` в параметры CMake.
2. Пересобрать проект.
3. Запустить цель **JournalTests** в Qt Creator или выполнить команды:

**При сборке через командную строку:**
```cmd
cd build
.\JournalTests.exe
```

**При сборке через Qt Creator:**
```cmd
cd build\Desktop_Qt_6_12_1_MinGW_64_bit_Debug
.\JournalTests.exe
```

### Измерение покрытия кода

**При сборке через командную строку:**
```cmd
cd build
del /s /q *.gcda *.gcno
.\JournalTests.exe
gcovr --root .. --filter "../lib/" --exclude "_deps" --exclude "tests" --gcov-ignore-errors --html --html-details -o coverage_report.html
```

Отчёт откроется в файле `coverage_report.html`. Покрытие бизнес-логики составляет ~80%.

## Документация

Документация генерируется из комментариев в коде с помощью **Doxygen**.

```cmd
cd Journal
doxygen Doxyfile
```

Результат сохраняется в папке `docs/html/`. Для просмотра открыть `docs/html/index.html` в браузере.

Документация содержит:

- Описание всех классов с диаграммами наследования
- Документацию методов с параметрами и возвращаемыми значениями
- Навигацию по файлам и модулям проекта

## Автор

Разработано в рамках курсовой работы по дисциплине **«Основы объектно-ориентированного программирования»**.

**Новосибирский государственный университет (НГУ)**, 2026.