# Лабораторная работа №13

**Тема:** Алгоритмы Прима и Краскала. Минимальное остовное дерево  
**Студент:** Щербинин Данил Вячеславович  
**Группа:** ПИЖ-б-о-25-2  
**Год:** 2026

## 1. Цель работы

Изучить минимальные остовные деревья, реализовать алгоритмы Прима и Краскала с DSU, сравнить их производительность и решить задачу прокладки дорог.

## 2. Теоретическая часть

Минимальное остовное дерево (MST) — дерево, соединяющее все вершины связного неориентированного графа с минимальной суммой весов рёбер. Оно содержит V−1 ребро и не имеет циклов.

Алгоритм Прима последовательно добавляет минимальное ребро, соединяющее построенное дерево с новой вершиной. Алгоритм Краскала сортирует рёбра по весу и добавляет их, если они не образуют цикл.

DSU — система непересекающихся множеств. Метод `find` находит представителя компоненты со сжатием пути, а `unite` объединяет компоненты по рангу.

### Анализ сложности

| Алгоритм | Время | Память с учётом графа |
|---|---|---|
| Прим с матрицей смежности | O(V²) | O(V²) |
| Прим с очередью и списком смежности | O((V+E) log V) | O(V+E) |
| Краскал с DSU | O(V+E log E) для E ≥ 2 | O(V+E) |

Здесь V — количество вершин, E — количество рёбер. Операции DSU имеют амортизированную сложность O(α(V)). В первой части генерация графа занимает O(V²). Во второй части вывод леса дополнительно перебирает его рёбра для каждой компоненты: O(C(V−C)α(V)+Vα(V)), где C — число компонент. В третьей части замеры не включают генерацию графа и вывод результатов; Краскал включает копирование списка рёбер.

## 3. Ход работы

### 3.1. Алгоритм Прима

**Файл `part1.cpp`**

![Задание](/lab_13_2sem/images/task1.png)

![Задание](/lab_13_2sem/images/variant1.png)

```cpp
#include <iostream>
#include <vector>
#include <queue>
#include <functional>
#include <random>
#include <climits>
using namespace std;

int prim(const vector<vector<pair<int,int>>>& graph) {
    int n = graph.size(), total = 0, count = 0;
    vector<int> key(n, INT_MAX), parent(n, -1);
    vector<bool> used(n, false);
    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;
    key[0] = 0;
    pq.push({0, 0});
    while (!pq.empty()) {
        auto [w, u] = pq.top();
        pq.pop();
        if (used[u]) continue;
        used[u] = true;
        total += w;
        count++;
        // Обновляем минимальные рёбра к соседям
        for (auto [v, weight] : graph[u]) {
            if (!used[v] && weight < key[v]) {
                key[v] = weight;
                parent[v] = u;
                pq.push({weight, v});
            }
        }
    }
    if (count != n) return -1;
    for (int i = 1; i < n; i++)
        cout << parent[i] << " - " << i << ": " << key[i] << '\n';
    cout << "Количество рёбер: " << count - 1 << '\n';
    return total;
}

int main() {
    const int n = 500;
    vector<vector<pair<int,int>>> graph(n);
    mt19937 rng(14);
    uniform_int_distribution<int> weight(1, 100), chance(1, 100);
    // Цепочка гарантирует связность графа
    for (int u = 0; u < n; u++) {
        for (int v = u + 1; v < n; v++) {
            if (v == u + 1 || chance(rng) <= 5) {
                int w = weight(rng);
                graph[u].push_back({v, w});
                graph[v].push_back({u, w});
            }
        }
    }
    cout << "Количество вершин: " << n << '\n';
    int total = prim(graph);
    if (total == -1) cout << "Граф не связный\n";
    else cout << "Вес MST: " << total << '\n';
}
```

**Результат работы:**

![Терминал](/lab_13_2sem/images/terminal1.png)

### 3.2. Алгоритм Краскала

**Файл `part2.cpp`**

![Задание](/lab_13_2sem/images/task2.png)

![Задание](/lab_13_2sem/images/variant2.png)

```cpp
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Edge { int u, v, weight; };

class DSU {
    vector<int> parent, rank;
public:
    DSU(int n) : parent(n), rank(n, 0) {
        for (int i = 0; i < n; i++) parent[i] = i;
    }
    int find(int x) {
        // Сжатие пути
        if (parent[x] != x) parent[x] = find(parent[x]);
        return parent[x];
    }
    bool unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return false;
        // Объединение по рангу
        if (rank[a] < rank[b]) swap(a, b);
        parent[b] = a;
        if (rank[a] == rank[b]) rank[a]++;
        return true;
    }
};

void kruskal(int n, vector<Edge> edges) {
    sort(edges.begin(), edges.end(), [](const Edge& a, const Edge& b) {
        return a.weight < b.weight;
    });
    DSU dsu(n);
    vector<Edge> forest;
    for (const auto& e : edges)
        if (dsu.unite(e.u, e.v)) forest.push_back(e);
    vector<vector<int>> components(n);
    for (int i = 0; i < n; i++) components[dsu.find(i)].push_back(i);
    int count = 0, total = 0;
    for (int i = 0; i < n; i++) {
        if (components[i].empty()) continue;
        cout << "Компонента " << ++count << ": ";
        for (int v : components[i]) cout << v << ' ';
        cout << '\n';
        int weight = 0;
        for (const auto& e : forest) {
            if (dsu.find(e.u) == i) {
                cout << e.u << " - " << e.v << ": " << e.weight << '\n';
                weight += e.weight;
            }
        }
        cout << "Вес дерева: " << weight << '\n';
        total += weight;
    }
    cout << "Количество компонент: " << count << '\n';
    cout << "Вес остовного леса: " << total << '\n';
}

int main() {
    kruskal(7, {{0,1,4},{0,2,3},{1,2,2},{3,4,5},{4,5,1},{3,5,7}});
}
```

**Результат работы:**

![Терминал](/lab_13_2sem/images/terminal2.png)

### 3.3. Применение MST

**Файл `part3.cpp`**

![Задание](/lab_13_2sem/images/task3.png)

```cpp
#include <iostream>
#include <vector>
#include <algorithm>
#include <queue>
#include <functional>
#include <chrono>
#include <random>
using namespace std;
using namespace chrono;

struct Edge { int u, v, weight; };

class DSU {
    vector<int> parent, rank;
public:
    DSU(int n) : parent(n), rank(n, 0) {
        for (int i = 0; i < n; i++) parent[i] = i;
    }
    int find(int x) {
        // Сжатие пути
        if (parent[x] != x) parent[x] = find(parent[x]);
        return parent[x];
    }
    bool unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return false;
        // Объединение по рангу
        if (rank[a] < rank[b]) swap(a, b);
        parent[b] = a;
        if (rank[a] == rank[b]) rank[a]++;
        return true;
    }
};

int kruskal(int n, vector<Edge> edges, bool show = false) {
    sort(edges.begin(), edges.end(), [](const Edge& a, const Edge& b) {
        return a.weight < b.weight;
    });
    DSU dsu(n);
    vector<Edge> tree;
    int total = 0;
    for (const auto& e : edges) {
        if (dsu.unite(e.u, e.v)) {
            tree.push_back(e);
            total += e.weight;
        }
    }
    if (tree.size() != n - 1) {
        if (show) {
            cout << "Соединить все города невозможно. Компоненты:\n";
            vector<vector<int>> components(n);
            for (int i = 0; i < n; i++) components[dsu.find(i)].push_back(i);
            for (const auto& c : components) {
                if (c.empty()) continue;
                for (int v : c) cout << char('A' + v) << ' ';
                cout << '\n';
            }
        }
        return -1;
    }
    if (show) {
        cout << "Минимальная стоимость: " << total << '\n';
        cout << "Дороги для строительства:\n";
        for (const auto& e : tree)
            cout << char('A' + e.u) << " - " << char('A' + e.v) << ": " << e.weight << '\n';
    }
    return total;
}

int prim(const vector<vector<pair<int,int>>>& graph) {
    int n = graph.size(), total = 0, count = 0;
    vector<bool> used(n, false);
    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;
    pq.push({0, 0});
    while (!pq.empty()) {
        auto [w, u] = pq.top(); pq.pop();
        if (used[u]) continue;
        used[u] = true;
        total += w;
        count++;
        for (auto [v, weight] : graph[u])
            if (!used[v]) pq.push({weight, v});
    }
    return count == n ? total : -1;
}

int main() {
    // Дороги из примера методички
    vector<Edge> roads = {{0,1,4},{0,2,3},{1,2,2},{1,3,2},{2,4,3},{3,4,5},{4,5,5}};
    kruskal(6, roads, true);
    cout << "\nПроверка несвязного графа:\n";
    roads.pop_back();
    kruskal(6, roads, true);

    // Сравнение на одинаковых связных графах разной плотности
    mt19937 rng(14);
    uniform_int_distribution<int> weight(1, 100), chance(1, 100);
    const int n = 100;
    for (int density : {20, 60, 90}) {
        vector<Edge> edges;
        vector<vector<pair<int,int>>> graph(n);
        for (int u = 0; u < n; u++) {
            for (int v = u + 1; v < n; v++) {
                if (v == u + 1 || chance(rng) <= density) {
                    int w = weight(rng);
                    edges.push_back({u, v, w});
                    graph[u].push_back({v, w});
                    graph[v].push_back({u, w});
                }
            }
        }
        auto start = steady_clock::now();
        int a = prim(graph);
        auto middle = steady_clock::now();
        int b = kruskal(n, edges);
        auto end = steady_clock::now();
        cout << "\nV = " << n << ", E = " << edges.size() << ", плотность около " << density << "%\n";
        cout << "Прим: " << duration<double, micro>(middle - start).count() << " мкс, вес = " << a << '\n';
        cout << "Краскал: " << duration<double, micro>(end - middle).count() << " мкс, вес = " << b << '\n';
        cout << "Веса совпадают: " << (a == b ? "да" : "нет") << '\n';
    }
}
```

**Результат работы:**

![Терминал](/lab_13_2sem/images/terminal3.png)

## 4. Контрольные вопросы

**1. Что такое минимальное остовное дерево (MST)?**  
Остовное дерево с минимальной суммой весов рёбер.

**2. Какие свойства имеет минимальное остовное дерево?**  
Содержит все вершины, V−1 ребро, не имеет циклов. При различных весах всех рёбер MST единственно.

**3. В чём заключается идея алгоритма Прима?**  
Добавлять минимальное ребро, соединяющее текущее дерево с новой вершиной.

**4. Какова временная сложность алгоритма Прима на матрице смежности?**  
O(V²).

**5. Какова временная сложность алгоритма Прима с приоритетной очередью?**  
O((V+E) log V) для простого графа со списком смежности.

**6. В чём заключается идея алгоритма Краскала?**  
Сортировать рёбра по весу и добавлять их без образования циклов.

**7. Что такое DSU и как она используется в алгоритме Краскала?**  
Структура непересекающихся множеств, позволяющая проверять принадлежность вершин одной компоненте и объединять компоненты.

**8. Какова временная сложность алгоритма Краскала?**  
O(E log E) для связного графа; дополнительно требуется O(V) на инициализацию DSU.

**9. В каких случаях алгоритм Прима эффективнее алгоритма Краскала?**  
На плотных графах при использовании матрицы смежности и реализации O(V²).

**10. В каких случаях алгоритм Краскала эффективнее алгоритма Прима?**  
Часто на разреженных графах, особенно при хранении графа списком рёбер.

**11. Как проверить, что построенное дерево является минимальным?**  
Проверить связность, отсутствие циклов и то, что каждое ребро вне дерева имеет вес не меньше максимального веса ребра на пути между его концами в дереве.

**12. Что произойдёт, если граф не связный?**  
Единого остовного дерева не существует. Можно построить минимальный остовный лес.

**13. Как модифицировать алгоритмы для поиска максимального остовного дерева?**  
В Приме выбирать максимальное доступное ребро, в Краскале сортировать рёбра по убыванию веса.

**14. Где применяются MST в реальной жизни?**  
При проектировании дорожных, электрических и компьютерных сетей.

**15. Как найти второй по минимальности вес MST?**  
Рассмотреть добавление каждого ребра вне MST и удаление одного ребра образовавшегося цикла. Выбрать минимальный полученный вес, строго превышающий вес MST. Если допускается другое дерево того же веса, равные варианты также учитываются.

## 5. Вывод

Реализованы алгоритмы Прима и Краскала с DSU, обработаны несвязные графы и решена задача прокладки дорог. Сравнение подтвердило совпадение весов MST.

