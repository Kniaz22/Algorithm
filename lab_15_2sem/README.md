# Лабораторная работа №15

**Тема:** Алгоритм Кнута-Морриса-Пратта. STL (обзор)  
**Студент:** Щербинин Данил Вячеславович  
**Группа:** ПИЖ-б-о-25-2  
**Вариант:** 14  
**Год:** 2026

## 1. Цель работы

Изучить алгоритм КМП, вычисление префикс-функции и применение контейнеров и алгоритмов STL.

## 2. Теоретическая часть

Алгоритм Кнута-Морриса-Пратта (КМП) предназначен для поиска всех вхождений образца в текст без возврата назад по тексту.

Префикс-функция `pi[i]` — длина наибольшего собственного префикса строки до позиции `i` включительно, совпадающего с её суффиксом. При несовпадении символов КМП использует переход `j = pi[j - 1]`, сохраняя информацию о совпавшей части образца. После нахождения вхождения такой же переход позволяет искать перекрывающиеся вхождения.

STL — стандартная библиотека шаблонов C++, предоставляющая контейнеры, итераторы и алгоритмы. В работе используются `vector`, `copy_if` и `back_inserter`. Алгоритм `copy_if` копирует только элементы, удовлетворяющие заданному условию.

### Анализ сложности

| Алгоритм | Время | Дополнительная память |
|---|---|---|
| Префикс-функция | O(m) | O(m) |
| КМП | O(n + m) | O(m) |
| Наивный поиск | O(nm) | O(1) |
| Фильтрация copy_if | O(k) | O(1) |

n — длина текста, m — длина непустого образца, k — число фильтруемых элементов. Память указана без учёта входных данных и выходных контейнеров. Хранение позиций требует O(r) памяти, где r — количество вхождений. Чтение файла целиком требует O(n) памяти. Третья часть в целом работает за O(n + m), поскольку r не превышает n.

## 3. Ход работы

**Задание:** 

![Задание](/lab_15_2sem/images/task1.png)

**Файл `part1.cpp`**

```cpp
#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <iterator>

using namespace std;

// Вычисление префикс-функции
vector<int> prefixFunction(const string& pattern) {
    vector<int> pi(pattern.size(), 0);
    for (int i = 1; i < (int)pattern.size(); i++) {
        int j = pi[i - 1];
        while (j > 0 && pattern[i] != pattern[j]) {
            j = pi[j - 1];
        }
        if (pattern[i] == pattern[j]) j++;
        pi[i] = j;
    }
    return pi;
}

// Поиск всех вхождений, включая перекрывающиеся
vector<int> kmpSearch(const string& text, const string& pattern) {
    vector<int> positions;
    if (pattern.empty()) return positions;
    vector<int> pi = prefixFunction(pattern);
    int j = 0;
    int m = pattern.size();
    for (int i = 0; i < (int)text.size(); i++) {
        while (j > 0 && text[i] != pattern[j]) {
            j = pi[j - 1];
        }
        if (text[i] == pattern[j]) j++;
        if (j == m) {
            positions.push_back(i - m + 1);
            j = pi[j - 1];
        }
    }
    return positions;
}

int main() {
    ifstream file("text.txt", ios::binary);
    if (!file) {
        cout << "Could not open text.txt\n";
        return 1;
    }
    // Чтение всего файла с сохранением переносов строк
    string text((istreambuf_iterator<char>(file)), istreambuf_iterator<char>());
    string pattern;
    cout << "Enter pattern: ";
    getline(cin, pattern);
    if (pattern.empty()) {
        cout << "Pattern must not be empty\n";
        return 1;
    }
    cout << "Prefix function: ";
    for (int x : prefixFunction(pattern)) cout << x << " ";
    cout << "\nMatch positions: ";
    vector<int> positions = kmpSearch(text, pattern);
    if (positions.empty()) cout << "not found";
    for (int pos : positions) cout << pos << " ";
    cout << "\nCount: " << positions.size() << endl;
    return 0;
}
```

**Содержимое `text.txt`:**

```text
ababaababcabab
```

**Результат работы:**

![Терминал](/lab_15_2sem/images/term1.png)

**Задание:**

![Задание](/lab_15_2sem/images/task2.png)

**Файл `part2.cpp`**

```cpp
#include <iostream>
#include <vector>
#include <algorithm>
#include <iterator>

using namespace std;

int main() {
    vector<int> numbers = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    vector<int> result;

    // Копирование только чётных элементов
    copy_if(numbers.begin(), numbers.end(), back_inserter(result),
            [](int x) { return x % 2 == 0; });

    cout << "Original array: ";
    for (int x : numbers) cout << x << " ";
    cout << "\nEven elements: ";
    for (int x : result) cout << x << " ";
    cout << endl;
    return 0;
}
```

**Результат работы:**

![Терминал](/lab_15_2sem/images/term2.png)

**Задание:** 

![Задание](/lab_15_2sem/images/task3.png)

**Файл `part3.cpp`**

```cpp
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <iterator>

using namespace std;

// Вычисление префикс-функции
vector<int> prefixFunction(const string& pattern) {
    vector<int> pi(pattern.size(), 0);
    for (int i = 1; i < (int)pattern.size(); i++) {
        int j = pi[i - 1];
        while (j > 0 && pattern[i] != pattern[j]) {
            j = pi[j - 1];
        }
        if (pattern[i] == pattern[j]) j++;
        pi[i] = j;
    }
    return pi;
}

// Поиск всех вхождений, включая перекрывающиеся
vector<int> kmpSearch(const string& text, const string& pattern) {
    vector<int> positions;
    if (pattern.empty()) return positions;
    vector<int> pi = prefixFunction(pattern);
    int j = 0;
    int m = pattern.size();
    for (int i = 0; i < (int)text.size(); i++) {
        while (j > 0 && text[i] != pattern[j]) {
            j = pi[j - 1];
        }
        if (text[i] == pattern[j]) j++;
        if (j == m) {
            positions.push_back(i - m + 1);
            j = pi[j - 1];
        }
    }
    return positions;
}

int main() {
    string text, pattern;
    cout << "Enter text: ";
    getline(cin, text);
    cout << "Enter pattern: ";
    getline(cin, pattern);
    if (pattern.empty()) {
        cout << "Pattern must not be empty\n";
        return 1;
    }
    vector<int> positions = kmpSearch(text, pattern);
    cout << "All positions: ";
    if (positions.empty()) cout << "not found";
    for (int pos : positions) cout << pos << " ";

    // Фильтрация вхождений по чётности позиции
    vector<int> result;
    copy_if(positions.begin(), positions.end(), back_inserter(result),
            [](int pos) { return pos % 2 == 0; });
    cout << "\nEven positions: ";
    if (result.empty()) cout << "not found";
    for (int pos : result) cout << pos << " ";
    cout << endl;
    return 0;
}
```

**Результат работы:**

![Терминал](/lab_15_2sem/images/term3.png)

## 4. Контрольные вопросы

**1. В чём заключается идея алгоритма Кнута-Морриса-Пратта?**  
Использовать информацию о совпавших символах, чтобы не возвращаться назад по тексту.

**2. Что такое префикс-функция и как она вычисляется?**  
Длина наибольшего собственного префикса, совпадающего с суффиксом. Вычисляется последовательно с использованием предыдущих значений.

**3. Какова временная сложность алгоритма КМП? Почему?**  
O(n + m): построение префикс-функции занимает O(m), поиск — O(n), поскольку суммарное число переходов назад ограничено числом увеличений индекса образца.

**4. Как работает восстановление по префикс-функции при несовпадении?**  
Индекс образца заменяется на `pi[j - 1]`, пока не найдётся совпадение или индекс не станет нулём.

**5. В чём преимущество КМП перед наивным алгоритмом?**  
КМП избегает повторной проверки уже совпавших частей текста и имеет линейную сложность.

**6. Какие контейнеры STL вы знаете? Какой контейнер когда лучше использовать?**  
vector — индексный доступ, list — вставки и удаления по известному итератору, set — уникальные упорядоченные элементы, map — пары ключ–значение, unordered_map — быстрый поиск по ключу в среднем.

**7. В чём разница между vector и list?**  
vector хранит элементы непрерывно и поддерживает доступ по индексу за O(1). list — двусвязный список с последовательным доступом и вставкой по итератору за O(1).

**8. В чём разница между set и unordered_set?**  
set хранит уникальные элементы в отсортированном порядке, поиск O(log n). unordered_set использует хеширование, поиск в среднем O(1), в худшем случае O(n).

**9. В чём разница между map и unordered_map?**  
map упорядочивает ключи и обеспечивает поиск за O(log n). unordered_map использует хеширование и обеспечивает поиск в среднем за O(1).

**10. Как работают итераторы в STL?**  
Итераторы позволяют обращаться к элементам контейнера и перемещаться между ними. begin() указывает на начало, end() — за последний элемент.

**11. Какие алгоритмы STL вы знаете? Приведите примеры.**  
sort — сортировка, find — поиск, count — подсчёт, copy_if — фильтрация, reverse — разворот, accumulate — накопление результата.

**12. Что такое лямбда-выражения в C++? Как они применяются с алгоритмами STL?**  
Это анонимные функциональные объекты, которые можно передавать алгоритмам, например условие чётности `[](int x) { return x % 2 == 0; }`.

**13. Как удалить элементы из контейнера во время итерации?**  
Для vector и list использовать `it = container.erase(it)` при удалении, иначе увеличивать итератор. Нельзя продолжать работу с недействительным итератором.

**14. Что такое идиома erase-remove?**  
Способ удаления элементов из последовательного контейнера, например `v.erase(remove(v.begin(), v.end(), x), v.end())`. remove перемещает сохраняемые элементы в начало, erase удаляет оставшийся хвост.

**15. Как можно изменить порядок обхода контейнера?**  
Для контейнеров с обратными итераторами использовать rbegin() и rend(). Для изменения самого порядка элементов можно применять sort или reverse к подходящим контейнерам.

## 5. Вывод

В ходе работы реализован алгоритм КМП для поиска в файле и введённом тексте. Изучены префикс-функция и фильтрация элементов средствами STL.


