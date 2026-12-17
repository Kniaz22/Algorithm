# Лабораторная работа №17

## Реализация мини-проекта с использованием алгоритмов и структур данных

**Выполнил:** Щербинин Данил Вячеславович  
**Группа:** ПИЖ-б-о-25-2  
**Уровень:** продвинутый  
**Вариант:** 14  
**Год:** 2026

## 1. Цель работы

Разработать мини-проект с использованием наследования, полиморфизма, контейнеров STL, сортировки, поиска, сериализации и обработки исключений. Реализовать консольное меню.

## 2. Теоретическая часть

Сериализация — преобразование состояния объектов в формат для сохранения. Десериализация восстанавливает объекты из файла. Текстовый формат удобен для чтения и проверки данных.

Исключения позволяют отделить обработку ошибок от основной логики: `try` содержит защищённый код, `throw` генерирует исключение, `catch` обрабатывает его. Умные указатели `unique_ptr` автоматически освобождают память.

## 3. Ход работы

### Постановка задачи

Вариант 14 — квартиры (страница 33 методички). Создать абстрактный класс квартиры и три производных класса: однокомнатная, двухкомнатная и трёхкомнатная квартира. Реализовать добавление, удаление, просмотр, сортировку по цене, площади и этажу, поиск по адресу, цене и количеству комнат, сохранение и загрузку текстового файла.

Поиск по цене выполняется по максимальной стоимости, по адресу — по подстроке с учётом регистра. Программа реализована в одном файле.

### Диаграмма классов UML

```mermaid
classDiagram
    class Apartment {
        <<abstract>>
        +string address
        +int price
        +int area
        +int floor
        +rooms() int
        +print() void
        +~Apartment()
    }
    class OneRoom {
        +rooms() int
    }
    class TwoRoom {
        +rooms() int
    }
    class ThreeRoom {
        +rooms() int
    }
    class Catalog {
        -vector~unique_ptr~ items
        +add()
        +check()
        +show()
        +remove()
        +sortItems()
        +search()
        +save(filename)
        +load(filename)
    }
    Apartment <|-- OneRoom
    Apartment <|-- TwoRoom
    Apartment <|-- ThreeRoom
    Catalog *-- Apartment
```

### Листинг программы main.cpp

```cpp
#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <algorithm>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <stdexcept>
#include <utility>
using namespace std;

// Базовый класс квартиры
class Apartment {
public:
    string address;
    int price, area, floor;
    Apartment(string a, int p, int s, int f) : address(a), price(p), area(s), floor(f) {
        if (a.empty() || p <= 0 || s <= 0 || f <= 0)
            throw out_of_range("Invalid apartment data");
    }
    virtual ~Apartment() = default;
    virtual int rooms() const = 0;
    void print() const {
        cout << address << " | Price: " << price << " | Area: " << area
             << " | Floor: " << floor << " | Rooms: " << rooms() << '\n';
    }
};
class OneRoom : public Apartment {
public:
    using Apartment::Apartment;
    int rooms() const override { return 1; }
};
class TwoRoom : public Apartment {
public:
    using Apartment::Apartment;
    int rooms() const override { return 2; }
};
class ThreeRoom : public Apartment {
public:
    using Apartment::Apartment;
    int rooms() const override { return 3; }
};

// Фабрика объектов
unique_ptr<Apartment> createApartment(int r, string a, int p, int s, int f) {
    if (r == 1) return make_unique<OneRoom>(a,p,s,f);
    if (r == 2) return make_unique<TwoRoom>(a,p,s,f);
    if (r == 3) return make_unique<ThreeRoom>(a,p,s,f);
    throw out_of_range("Invalid room count");
}

string readText(const string& prompt) {
    cout << prompt;
    string text;
    if (!getline(cin,text)) throw runtime_error("Input closed");
    return text;
}

// Проверка числа и диапазона с повторным запросом
int readInt(const string& prompt, int low, int high) {
    while (true) {
        string text = readText(prompt);
        try {
            istringstream in(text);
            long long n;
            char extra;
            if (!(in >> n) || (in >> extra)) throw invalid_argument("Enter an integer");
            if (n < low || n > high) throw out_of_range("Number out of range");
            return static_cast<int>(n);
        } catch (const exception& e) { cout << "Error: " << e.what() << '\n'; }
    }
}

class Catalog {
    vector<unique_ptr<Apartment>> items;
public:
    void add() {
        int r = readInt("Rooms (1-3): ",1,3);
        string a = readText("Address: ");
        int p = readInt("Price: ",1,2147483647);
        int s = readInt("Area (m2): ",1,100000);
        int f = readInt("Floor: ",1,1000);
        items.push_back(createApartment(r,a,p,s,f));
        cout << "Added\n";
    }
    void check() const {
        if (items.empty()) throw logic_error("Catalog is empty");
    }
    void show() const {
        check();
        for (size_t i=0; i<items.size(); ++i) {
            cout << i+1 << ". "; items[i]->print();
        }
    }
    void remove() {
        check();
        int i = readInt("Apartment number: ",1,2147483647);
        if (static_cast<size_t>(i)>items.size()) throw out_of_range("Apartment not found");
        items.erase(items.begin()+i-1);
        cout << "Removed\n";
    }
    // Сортировка по выбранному критерию
    void sortItems() {
        check();
        int c = readInt("1. Price 2. Area 3. Floor: ",1,3);
        sort(items.begin(),items.end(),[c](const auto& a,const auto& b) {
            if (c==1) return a->price < b->price;
            if (c==2) return a->area < b->area;
            return a->floor < b->floor;
        });
        show();
    }
    // Линейный поиск по адресу, цене или комнатам
    void search() const {
        check();
        int c = readInt("1. Address 2. Max price 3. Rooms: ",1,3);
        string a;
        int n=0;
        if (c==1) a=readText("Address or part of it: ");
        else n=readInt("Value: ",1,c==3?3:2147483647);
        bool found=false;
        for (const auto& x:items) {
            if ((c==1 && x->address.find(a)!=string::npos) ||
                (c==2 && x->price<=n) || (c==3 && x->rooms()==n)) {
                x->print(); found=true;
            }
        }
        if (!found) cout << "No matches\n";
    }
    // Сохранение типа и полей каждого объекта
    void save(const string& filename) const {
        ofstream out(filename);
        if (!out) throw runtime_error("Cannot open file for writing");
        for (const auto& x:items)
            out << x->rooms() << ' ' << quoted(x->address) << ' ' << x->price
                << ' ' << x->area << ' ' << x->floor << '\n';
        out.close();
        if (!out) throw runtime_error("Write failed");
        cout << "Saved\n";
    }
    // Загрузка во временный контейнер защищает старые данные при ошибке
    void load(const string& filename) {
        ifstream in(filename);
        if (!in) throw runtime_error("Cannot open file for reading");
        vector<unique_ptr<Apartment>> temp;
        string line;
        while (getline(in,line)) {
            istringstream row(line);
            int r,p,s,f; string a; char extra;
            if (!(row >> r >> quoted(a) >> p >> s >> f) || (row >> extra))
                throw runtime_error("Invalid file format");
            temp.push_back(createApartment(r,a,p,s,f));
        }
        if (in.bad() || !in.eof()) throw runtime_error("Read failed");
        items=move(temp);
        cout << "Loaded: " << items.size() << '\n';
    }
};

int main() {
    Catalog catalog;
    while (cin) {
        cout << "\n1. Add\n2. Show\n3. Remove\n4. Sort\n5. Search\n6. Save\n7. Load\n0. Exit\n";
        try {
            int c=readInt("Choice: ",0,7);
            switch(c) {
                case 0: return 0;
                case 1: catalog.add(); break;
                case 2: catalog.show(); break;
                case 3: catalog.remove(); break;
                case 4: catalog.sortItems(); break;
                case 5: catalog.search(); break;
                case 6: {
                    string file=readText("Filename: ");
                    try { catalog.save(file); }
                    catch (const runtime_error& e) {
                        cout << "Error: " << e.what() << '\n';
                        catalog.save(readText("Try another filename: "));
                    }
                    break;
                }
                case 7: catalog.load(readText("Filename: ")); break;
            }
        } catch (const exception& e) { cout << "Error: " << e.what() << '\n'; }
    }
}
```

### Результаты работы

Программа скомпилирована с использованием C++17. При тестовом запуске добавлены две квартиры, выполнены сортировка по цене, поиск двухкомнатной квартиры, сохранение, удаление и повторная загрузка.

Фрагмент вывода после сортировки:

```text
1. Park Street 5 | Price: 3000000 | Area: 35 | Floor: 2 | Rooms: 1
2. Main Street 10 | Price: 5000000 | Area: 55 | Floor: 3 | Rooms: 2
```

После сохранения и повторной загрузки получено `Loaded: 2`.

<!-- Вставить скриншоты меню, добавления, сортировки и поиска -->


<!-- Вставить скриншоты сохранения, загрузки и обработки ошибок -->


### Анализ сложности

| Операция | Временная сложность |
|---|---|
| Добавление | O(1) амортизированно |
| Удаление | O(n) |
| Сортировка | O(n log n) сравнений |
| Поиск | O(n) проверок объектов |
| Сохранение и загрузка | O(n) при ограниченной длине записей |

Память коллекции — O(n) при ограниченной длине адресов. При загрузке используется временный контейнер, чтобы не потерять прежние данные при ошибке.

### Анализ использования исключений

| Ситуация | Исключение | Обработка |
|---|---|---|
| Файл не открывается при загрузке | runtime_error | Сообщение, возврат в меню |
| Ошибка открытия или записи файла | runtime_error | Предложение другого имени файла |
| Вместо числа введён текст | invalid_argument | Повторный запрос |
| Число вне диапазона | out_of_range | Повторный запрос |
| Удаление несуществующей квартиры | out_of_range | Сообщение об ошибке |
| Обращение к пустой коллекции | logic_error | Сообщение об ошибке |
| Некорректный формат записи | runtime_error | Прежняя коллекция сохраняется |

При тестировании получены сообщения `Catalog is empty`, `Enter an integer`, `Number out of range`, `Cannot open file for writing`, `Apartment not found` и `Cannot open file for reading`. После ошибки записи успешно выполнено сохранение под другим именем.

## 4. Контрольные вопросы

1. **Что такое сериализация? Для чего она нужна?**  
   Преобразование состояния объектов в формат для хранения или передачи.
2. **Какие способы сериализации в C++ вы знаете?**  
   Текстовая, бинарная и сериализация с использованием библиотек.
3. **В чём преимущества и недостатки текстовой сериализации?**  
   Данные легко читать и редактировать, но они могут занимать больше места и требовать преобразования типов.
4. **В чём преимущества и недостатки бинарной сериализации?**  
   Обычно компактнее и быстрее, но сложнее читать и переносить между платформами.
5. **Что такое исключение? Для чего нужен механизм исключений?**  
   Исключение сообщает об ошибочной ситуации и передаёт управление обработчику.
6. **Какие конструкции используются для работы с исключениями?**  
   `try`, `catch`, `throw`.
7. **В чём разница между catch (const std::exception& e) и catch (...)?**  
   Первый перехватывает стандартные исключения и их наследников, второй — любые исключения.
8. **Какие стандартные классы исключений вы знаете?**  
   `runtime_error`, `logic_error`, `invalid_argument`, `out_of_range`, `bad_alloc`.
9. **Как создать собственный класс исключения?**  
   Например, унаследовать класс от `runtime_error` и передать сообщение в конструктор базового класса.
10. **Почему деструкторы не должны выбрасывать исключения?**  
    Исключение при раскрутке стека может привести к вызову `terminate()`.
11. **Как обрабатывать ошибки ввода данных пользователем с помощью исключений?**  
    Проверять формат и диапазон, генерировать исключение и повторять запрос в обработчике.
12. **Как обрабатывать ошибки при работе с файлами с помощью исключений?**  
    Проверять состояние потока при открытии, чтении и записи, при ошибке генерировать исключение.
13. **Что такое RAII? Как он связан с исключениями?**  
    Управление ресурсами через время жизни объектов. Деструкторы освобождают ресурсы при обычном выходе и раскрутке стека.
14. **Как обрабатывать ошибки выделения памяти (std::bad_alloc)?**  
    Перехватывать `bad_alloc` по константной ссылке, сообщать об ошибке и продолжать работу только при возможности безопасного восстановления.
15. **В каких ситуациях в вашем проекте используются исключения?**  
    При ошибках ввода, работе с файлами, обращении к пустой коллекции и удалении несуществующих квартир.

## 5. Вывод

Разработана система управления каталогом квартир с использованием наследования, полиморфизма и STL. Реализованы сортировка, поиск, сериализация и обработка исключений.

**Git-репозиторий:** https://github.com/Kniaz22/Algorithm
