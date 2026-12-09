# Лабораторная работа №10

**Тема:** AVL-дерево. Префиксное дерево (Trie)  
**Студент:** Щербинин Данил Вячеславович  
**Группа:** ПИЖ-б-о-25-2  
**Год:** 2026

## 1. Цель работы

Изучить AVL-деревья, способы их балансировки и префиксные деревья. Реализовать основные операции и сравнить производительность AVL и BST.

## 2. Теоретическая часть

**AVL-дерево** — самобалансирующееся бинарное дерево поиска, в котором разность высот левого и правого поддеревьев каждого узла не превышает единицы по модулю.

Фактор баланса вычисляется как `BF = height(left) - height(right)`. Для восстановления баланса применяются правый, левый, лево-правый и право-левый повороты.

**Trie** — префиксное дерево для хранения строк. Общие префиксы слов используют общие ветви. Для частотного словаря в конечном узле хранится количество вхождений слова.

### Анализ сложности

| Операция | BST (средний / худший случай) | AVL | Trie |
|---|---|---|---|
| Вставка | O(log n) / O(n) | O(log n) | O(m log k) |
| Поиск | O(log n) / O(n) | O(log n) | O(m log k) |
| Удаление | O(log n) / O(n) | O(log n) | O(m log k) |
| Память структуры | O(n) | O(n) | O(S) |

Здесь n — число узлов дерева, m — длина слова, k — размер алфавита, S — суммарная длина различных слов (верхняя оценка памяти Trie). В данной реализации Trie использует `map`, поэтому переход к потомку занимает O(log k). При фиксированном алфавите операции занимают O(m). Построение AVL из отсортированного массива различных ключей занимает O(n), отдельный поворот — O(1).

## 3. Ход работы

### 3.1. AVL-дерево

**Файл `part1.cpp`**

![Задание](/lab_10_2sem/images/task1.png)

![Задание](/lab_10_2sem/images/variant1.png)

```cpp
#include <iostream>
#include <algorithm>
using namespace std;

struct Node {
    int key, h = 1;
    Node *left = nullptr, *right = nullptr;
    Node(int k) : key(k) {}
    ~Node() { delete left; delete right; }
};

int height(Node* n) { return n ? n->h : 0; }
int factor(Node* n) { return height(n->left) - height(n->right); }
void update(Node* n) { n->h = 1 + max(height(n->left), height(n->right)); }

// Правый поворот
Node* rightRotate(Node* y) {
    Node* x = y->left;
    y->left = x->right;
    x->right = y;
    update(y); update(x);
    return x;
}

// Левый поворот
Node* leftRotate(Node* x) {
    Node* y = x->right;
    x->right = y->left;
    y->left = x;
    update(x); update(y);
    return y;
}

Node* balance(Node* n) {
    update(n);
    if (factor(n) > 1) {
        if (factor(n->left) < 0) n->left = leftRotate(n->left);
        return rightRotate(n);
    }
    if (factor(n) < -1) {
        if (factor(n->right) > 0) n->right = rightRotate(n->right);
        return leftRotate(n);
    }
    return n;
}

Node* insert(Node* n, int key) {
    if (!n) return new Node(key);
    if (key < n->key) n->left = insert(n->left, key);
    else if (key > n->key) n->right = insert(n->right, key);
    return balance(n);
}

bool search(Node* n, int key) {
    while (n) {
        if (key == n->key) return true;
        n = key < n->key ? n->left : n->right;
    }
    return false;
}

Node* remove(Node* n, int key) {
    if (!n) return nullptr;
    if (key < n->key) n->left = remove(n->left, key);
    else if (key > n->key) n->right = remove(n->right, key);
    else {
        if (!n->left || !n->right) {
            Node* child = n->left ? n->left : n->right;
            n->left = n->right = nullptr;
            delete n;
            return child;
        }
        Node* next = n->right;
        while (next->left) next = next->left;
        n->key = next->key;
        n->right = remove(n->right, next->key);
    }
    return balance(n);
}

// Середина отсортированного массива становится корнем
Node* build(const int a[], int left, int right) {
    if (left > right) return nullptr;
    int mid = left + (right - left) / 2;
    Node* n = new Node(a[mid]);
    n->left = build(a, left, mid - 1);
    n->right = build(a, mid + 1, right);
    update(n);
    return n;
}

// Вывод дерева для демонстрации балансировки
void print(Node* n, int level = 0) {
    if (!n) return;
    print(n->right, level + 1);
    for (int i = 0; i < level; i++) cout << "    ";
    cout << n->key << " (h=" << n->h << ", bf=" << factor(n) << ")\n";
    print(n->left, level + 1);
}

int main() {
    Node* root = nullptr;
    for (int k : {10, 20, 30, 40, 50, 25}) root = insert(root, k);
    cout << "AVL after insertion:\n"; print(root);
    cout << "Search 25: " << search(root, 25) << '\n';
    root = remove(root, 30);
    cout << "After removing 30:\n"; print(root);
    delete root;
    int a[] = {1, 2, 3, 4, 5, 6, 7};
    root = build(a, 0, 6);
    cout << "AVL from sorted array:\n"; print(root);
    delete root;
}
```

**Результат работы:**

![Терминал](/lab_10_2sem/images/terminal1.png)


### 3.2. Префиксное дерево (Trie)

**Файл `part2.cpp`**

![Задание](/lab_10_2sem/images/task2.png)

![Задание](/lab_10_2sem/images/variant2.png)

```cpp
#include <iostream>
#include <string>
#include <map>
using namespace std;

struct Trie {
    map<char, Trie> children;
    int count = 0;

    // Каждая вставка увеличивает частоту слова
    void insert(const string& word) {
        Trie* p = this;
        for (char c : word) p = &p->children[c];
        p->count++;
    }

    // Возвращаем число вхождений, 0 означает отсутствие слова
    int search(const string& word) const {
        const Trie* p = this;
        for (char c : word) {
            auto it = p->children.find(c);
            if (it == p->children.end()) return 0;
            p = &it->second;
        }
        return p->count;
    }

    // Удаляем одно вхождение и освобождаем ненужные ветви
    bool remove(const string& word, size_t i = 0) {
        if (i == word.size()) {
            if (count == 0) return false;
            count--;
            return true;
        }
        auto it = children.find(word[i]);
        if (it == children.end() || !it->second.remove(word, i + 1)) return false;
        if (it->second.count == 0 && it->second.children.empty()) children.erase(it);
        return true;
    }
};

int main() {
    Trie trie;
    for (string word : {"cat", "car", "cat", "dog", "cat", "car"}) trie.insert(word);
    for (string word : {"cat", "car", "dog", "bird"})
        cout << word << ": " << trie.search(word) << '\n';
    trie.remove("cat");
    cout << "cat after removal: " << trie.search("cat") << '\n';
    trie.remove("dog");
    cout << "dog after removal: " << trie.search("dog") << '\n';
}
```

**Результат работы:**

![Терминал](/lab_10_2sem/images/terminal2.png)

### 3.3. Сравнительный анализ AVL и BST

**Файл `part3.cpp`**

![Задание](/lab_10_2sem/images/task3.png)

```cpp
#include <iostream>
#include <algorithm>
#include <vector>
#include <numeric>
#include <random>
#include <chrono>
#include <iomanip>

using namespace std;

struct Node {
    int key, h = 1;
    Node *left = nullptr, *right = nullptr;
    Node(int k) : key(k) {}
    ~Node() { delete left; delete right; }
};

int height(Node* n) { return n ? n->h : 0; }
int factor(Node* n) { return height(n->left) - height(n->right); }
void update(Node* n) { n->h = 1 + max(height(n->left), height(n->right)); }

// Правый поворот
Node* rightRotate(Node* y) {
    Node* x = y->left;
    y->left = x->right;
    x->right = y;
    update(y); update(x);
    return x;
}

// Левый поворот
Node* leftRotate(Node* x) {
    Node* y = x->right;
    x->right = y->left;
    y->left = x;
    update(x); update(y);
    return y;
}

Node* balance(Node* n) {
    update(n);
    if (factor(n) > 1) {
        if (factor(n->left) < 0) n->left = leftRotate(n->left);
        return rightRotate(n);
    }
    if (factor(n) < -1) {
        if (factor(n->right) > 0) n->right = rightRotate(n->right);
        return leftRotate(n);
    }
    return n;
}

Node* insertAVL(Node* n, int key) {
    if (!n) return new Node(key);
    if (key < n->key) n->left = insertAVL(n->left, key);
    else if (key > n->key) n->right = insertAVL(n->right, key);
    return balance(n);
}

bool search(Node* n, int key) {
    while (n) {
        if (key == n->key) return true;
        n = key < n->key ? n->left : n->right;
    }
    return false;
}


// Вставка в обычное BST без балансировки
Node* insertBST(Node* root, int key) {
    if (!root) return new Node(key);
    Node* current = root;
    while (true) {
        if (key == current->key) return root;
        if (key < current->key) {
            if (!current->left) {
                current->left = new Node(key);
                return root;
            }
            current = current->left;
        } else {
            if (!current->right) {
                current->right = new Node(key);
                return root;
            }
            current = current->right;
        }
    }
}

int main() {
    using Clock = chrono::steady_clock;
    // Одинаковые данные для обоих деревьев
    mt19937 gen(42);
    cout << left << setw(8) << "N" << setw(12) << "Data"
         << setw(15) << "AVL insert" << setw(15) << "BST insert"
         << setw(15) << "AVL search" << setw(15) << "BST search" << '\n';
    cout << "Time in microseconds\n";
    for (int n : {1000, 5000, 10000}) {
        for (bool sorted : {false, true}) {
            vector<int> a(n);
            iota(a.begin(), a.end(), 1);
            if (!sorted) shuffle(a.begin(), a.end(), gen);
            Node *avl = nullptr, *bst = nullptr;
            // Измеряем время вставки в AVL и BST
            auto t1 = Clock::now();
            for (int k : a) avl = insertAVL(avl, k);
            auto t2 = Clock::now();
            for (int k : a) bst = insertBST(bst, k);
            auto t3 = Clock::now();
            // Измеряем время поиска в обоих деревьях
            // Счётчик не позволяет оптимизатору убрать поиск
            volatile int found = 0;
            for (int k : a) found += search(avl, k);
            auto t4 = Clock::now();
            for (int k : a) found += search(bst, k);
            auto t5 = Clock::now();
            cout << setw(8) << n << setw(12) << (sorted ? "sorted" : "random")
                 << setw(15) << chrono::duration_cast<chrono::microseconds>(t2-t1).count()
                 << setw(15) << chrono::duration_cast<chrono::microseconds>(t3-t2).count()
                 << setw(15) << chrono::duration_cast<chrono::microseconds>(t4-t3).count()
                 << setw(15) << chrono::duration_cast<chrono::microseconds>(t5-t4).count() << '\n';
            if (found != 2*n) return 1;
            delete avl;
            // Освобождаем вырожденное BST без глубокой рекурсии
            vector<Node*> nodes{bst};
            while (!nodes.empty()) {
                Node* p = nodes.back(); nodes.pop_back();
                if (p->left) nodes.push_back(p->left);
                if (p->right) nodes.push_back(p->right);
                p->left = p->right = nullptr;
                delete p;
            }
        }
    }
}
```

**Результат работы:**

![Терминал](/lab_10_2sem/images/terminal3.png)

## 4. Контрольные вопросы

### AVL-дерево

**2. Что такое AVL-дерево? В чём его отличие от обычного BST?**  
AVL — бинарное дерево поиска, автоматически поддерживающее баланс высот поддеревьев.

**3. Что такое фактор баланса? Как он вычисляется?**  
Разность высот левого и правого поддеревьев. Допустимые значения: -1, 0, 1.

**4. Какие существуют типы поворотов в AVL-дереве?**  
Правый, левый, лево-правый и право-левый.

**5. Когда применяется правый поворот? Левый поворот?**  
Правый — при перевесе левого поддерева в случае LL, левый — при перевесе правого в случае RR.

**6. Когда применяется левый-правый поворот? Правый-левый?**  
Лево-правый — при перевесе слева с более высоким правым поддеревом левого потомка. Право-левый — в зеркальном случае.

**7. Какова сложность операций в AVL-дереве?**  
Вставка, поиск и удаление — O(log n).

**8. Почему AVL-дерево называется самобалансирующимся?**  
После изменения структуры оно автоматически восстанавливает баланс с помощью поворотов.

**9. Как часто происходит балансировка при вставке?**  
Баланс проверяется после каждой вставки на пути к корню. Для восстановления баланса достаточно одного одиночного или двойного поворота.

**10. Чем AVL-дерево отличается от красно-чёрного дерева?**  
AVL поддерживает более строгий баланс высот. Красно-чёрное дерево использует правила окраски узлов и допускает менее строгий баланс.

**11. В каких случаях AVL-дерево эффективнее BST?**  
При поиске и вставке в дерево, которое без балансировки сильно увеличивает высоту, например на отсортированных данных.

### Префиксное дерево (Trie)

**13. Что такое Trie (префиксное дерево)? Для решения каких задач оно используется?**  
Дерево для хранения строк с общими префиксами. Используется в словарях, поиске по префиксу и автодополнении.

**14. Какова сложность поиска в Trie? От чего она зависит?**  
O(m) при переходах за постоянное время, где m — длина слова. При использовании map — O(m log k).

**15. Какая структура данных эффективнее для строк: Trie или хеш-таблица?**  
Trie удобнее для поиска по префиксу, хеш-таблица — для поиска точного совпадения. Выбор зависит от задачи.

**16. Как реализовать автодополнение с помощью Trie?**  
Найти узел заданного префикса и обойти его поддерево, собирая все завершённые слова.

**17. Каковы недостатки Trie? Какой объём памяти он требует?**  
Trie может занимать много памяти из-за хранения узлов и связей. Верхняя оценка — O(S) при хранении только существующих переходов.

## 5. Вывод

В ходе работы реализованы AVL-дерево и Trie с частотным словарём. Изучены механизмы балансировки и влияние структуры дерева на производительность поиска и вставки.


