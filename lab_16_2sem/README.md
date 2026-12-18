# Лабораторная работа №16

## Проектирование иерархии классов. Наследование и полиморфизм

**Выполнил:** Щербинин Данил Вячеславович  
**Группа:** ПИЖ-б-о-25-2  
**Вариант:** 14  
**Год:** 2026

## 1. Цель работы

Изучить наследование, полиморфизм, абстрактные классы и паттерн «Стратегия», научиться проектировать иерархии классов и строить UML-диаграммы.

## 2. Теоретическая часть

Наследование позволяет создавать производные классы на основе базового. Полиморфизм обеспечивает вызов нужной реализации виртуального метода через указатель на базовый класс. Абстрактный класс содержит чисто виртуальные методы и не допускает создания собственных экземпляров.

Паттерн «Стратегия» позволяет заменять алгоритм во время выполнения программы. UML-диаграмма отображает классы, их поля, методы и связи.

## 3. Ход работы

**Задание:**

![Задание](/lab_16_2sem/images/task1.png)

![Задание](/lab_16_2sem/images/var1.png)

**UML-диаграмма:**

```mermaid
classDiagram
    class Encryption {
        <<abstract>>
        -int count$
        +getCount() int$
        +encrypt(text) string
        +decrypt(text) string
        +clone() unique_ptr
        +~Encryption()
    }
    class Caesar {
        -int shift
        +Caesar(key)
        +encrypt(text) string
        +decrypt(text) string
        +clone() unique_ptr
    }
    class XorCipher {
        -unsigned char key
        +XorCipher(key)
        +encrypt(text) string
        +decrypt(text) string
        +clone() unique_ptr
    }
    class Encryptor {
        -unique_ptr strategy
        +setStrategy(strategy)
        +encrypt(text) string
        +decrypt(text) string
    }
    Encryption <|-- Caesar
    Encryption <|-- XorCipher
    Encryptor *-- Encryption
```

Функция `createEncryption()` является фабрикой и создаёт объект выбранного класса. `Encryptor` хранит текущую стратегию через `unique_ptr`. Метод `clone()` создаёт независимую копию объекта. Счётчик увеличивается при создании и копировании объекта и уменьшается при уничтожении.

### main.cpp

```cpp
#include <iostream>
#include <string>
#include <memory>
#include <utility>

using namespace std;

// Абстрактный класс стратегии шифрования
class Encryption {
    static int count;
public:
    Encryption() { ++count; }
    Encryption(const Encryption&) { ++count; }
    virtual ~Encryption() { --count; }
    static int getCount() { return count; }
    virtual string encrypt(const string& text) const = 0;
    virtual string decrypt(const string& text) const = 0;
    virtual unique_ptr<Encryption> clone() const = 0;
};

int Encryption::count = 0;

// Шифр Цезаря
class Caesar : public Encryption {
    int shift;
public:
    Caesar(int key) : shift((key % 26 + 26) % 26) {}
    string encrypt(const string& text) const override {
        string result = text;
        for (char& c : result) {
            if (c >= 'A' && c <= 'Z') c = 'A' + (c - 'A' + shift) % 26;
            else if (c >= 'a' && c <= 'z') c = 'a' + (c - 'a' + shift) % 26;
        }
        return result;
    }
    string decrypt(const string& text) const override {
        string result = text;
        for (char& c : result) {
            if (c >= 'A' && c <= 'Z') c = 'A' + (c - 'A' + 26 - shift) % 26;
            else if (c >= 'a' && c <= 'z') c = 'a' + (c - 'a' + 26 - shift) % 26;
        }
        return result;
    }
    unique_ptr<Encryption> clone() const override {
        return make_unique<Caesar>(*this);
    }
};

// Шифрование XOR
class XorCipher : public Encryption {
    unsigned char key;
public:
    XorCipher(unsigned char k) : key(k) {}
    string encrypt(const string& text) const override {
        string result = text;
        for (char& c : result) c = static_cast<char>(static_cast<unsigned char>(c) ^ key);
        return result;
    }
    string decrypt(const string& text) const override {
        return encrypt(text);
    }
    unique_ptr<Encryption> clone() const override {
        return make_unique<XorCipher>(*this);
    }
};

// Фабрика объектов
unique_ptr<Encryption> createEncryption(int type, int key) {
    if (type == 1) return make_unique<Caesar>(key);
    if (type == 2) return make_unique<XorCipher>(key);
    return nullptr;
}

// Контекст паттерна Стратегия
class Encryptor {
    unique_ptr<Encryption> strategy;
public:
    void setStrategy(unique_ptr<Encryption> s) {
        strategy = move(s);
    }
    string encrypt(const string& text) const { return strategy->encrypt(text); }
    string decrypt(const string& text) const { return strategy->decrypt(text); }
};

int main() {
    string text = "Hello World";
    Encryptor context;
    cout << "Original: " << text << '\n';
    {
        auto caesar = createEncryption(1, 3);
        auto copy = caesar->clone();
        context.setStrategy(move(caesar));
        string encrypted = context.encrypt(text);
        cout << "Caesar: " << encrypted << '\n';
        cout << "Decrypted: " << context.decrypt(encrypted) << '\n';
        cout << "Clone: " << copy->encrypt(text) << '\n';
        cout << "Active objects: " << Encryption::getCount() << '\n';
        context.setStrategy(createEncryption(2, 42));
        encrypted = context.encrypt(text);
        // Байты XOR выводятся числами, чтобы избежать управляющих символов
        cout << "XOR bytes: ";
        for (unsigned char c : encrypted) cout << static_cast<int>(c) << ' ';
        cout << "\nDecrypted: " << context.decrypt(encrypted) << '\n';
    }
    cout << "Active objects: " << Encryption::getCount() << '\n';
    return 0;
}
```

**Результат:**

![Задание](/lab_16_2sem/images/term1.png)


## 4. Контрольные вопросы

1. **Что такое наследование? Какие виды наследования есть в C++?**  
   Создание класса на основе другого. Виды доступа при наследовании: public, protected, private.
2. **Что такое открытое (public) наследование? Какое отношение оно реализует?**  
   Сохраняет открытый и защищённый доступ к соответствующим членам базового класса. Реализует отношение «is a».
3. **Что такое виртуальный метод? Для чего он нужен?**  
   Метод, реализация которого выбирается по фактическому типу объекта при полиморфном вызове.
4. **Что такое чисто виртуальный метод и абстрактный класс?**  
   Чисто виртуальный метод объявляется с `= 0`. Класс с таким методом является абстрактным.
5. **Почему деструктор базового класса должен быть виртуальным?**  
   Для корректного уничтожения производного объекта через указатель на базовый класс.
6. **Что такое позднее связывание (динамический полиморфизм)?**  
   Выбор реализации виртуального метода во время выполнения программы.
7. **Как переопределить метод в производном классе? Что такое override?**  
   Объявить метод с соответствующей сигнатурой. `override` позволяет компилятору проверить корректность переопределения.
8. **Что такое RTTI? Как работает dynamic_cast?**  
   RTTI предоставляет информацию о типах во время выполнения. `dynamic_cast` проверяет допустимость полиморфного преобразования; при неудаче возвращает nullptr для указателя или выбрасывает std::bad_cast для ссылки.
9. **Как вызвать метод базового класса из производного?**  
   Использовать `Base::method()`.
10. **Что такое диаграмма классов UML? Какие основные элементы?**  
    Графическое представление классов, полей, методов и связей между классами.
11. **Что такое паттерн «Стратегия»? Где он применяется?**  
    Паттерн взаимозаменяемых алгоритмов, например шифрования или сортировки.
12. **Что такое виртуальный деструктор? Почему он важен?**  
    Деструктор, объявленный с `virtual`. Обеспечивает правильное уничтожение производных объектов через базовый указатель.

## 5. Вывод

В ходе работы реализована иерархия классов шифрования с использованием наследования, полиморфизма, фабрики объектов и паттерна «Стратегия». Проверена работа шифрования, расшифровки, клонирования и подсчёта объектов.


