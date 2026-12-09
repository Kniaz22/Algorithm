# Лабораторная работа №11

**Тема:** Представление графов. DFS и BFS  
**Студент:** Щербинин Данил Вячеславович  
**Группа:** ПИЖ-б-о-25-2  
**Год:** 2026

## 1. Цель работы

Изучить способы представления графов, реализовать обходы DFS и BFS, поиск мостов, компонент связности и кратчайшего пути.

## 2. Теоретическая часть

**Граф** — множество вершин и рёбер, соединяющих их. В неориентированном графе рёбра не имеют направления.

**Матрица смежности** — квадратная матрица, в которой единица обозначает наличие ребра, а ноль — его отсутствие. **Список смежности** хранит соседей каждой вершины.

**DFS** — поиск в глубину, выполняемый с помощью рекурсии или стека. **BFS** — поиск в ширину, использующий очередь и позволяющий находить кратчайшие пути в невзвешенном графе.

**Мост** — ребро, удаление которого увеличивает количество компонент связности. Для поиска мостов используются время входа `tin` и минимальное достижимое время входа `low`. Ребро дерева DFS (v, u) является мостом, если `low[u] > tin[v]`.

### Задание по варианту 14

1. Реализовать неориентированный граф на основе матрицы смежности с добавлением и удалением рёбер.
2. Реализовать рекурсивный DFS, BFS и поиск количества мостов. Дополнительно реализовать итеративный DFS согласно критериям оценивания.
3. Реализовать ввод графа, обходы DFS и BFS, вывод компонент связности и поиск кратчайшего пути между выбранными вершинами.

### Анализ сложности

| Операция | Матрица смежности | Список смежности |
|---|---|---|
| Хранение графа | O(V²) | O(V + E) |
| Проверка наличия ребра | O(1) | O(deg(v)) |
| Перебор соседей | O(V) | O(deg(v)) |
| Добавление ребра | O(1) | O(1) амортизированно |
| Удаление ребра | O(1) | O(deg(u) + deg(v)) |
| DFS и BFS | O(V²) | O(V + E) |
| Поиск мостов | O(V²) | O(V + E) |
| Поиск компонент связности | O(V²) | O(V + E) |
| Поиск кратчайшего пути BFS | O(V²) | O(V + E) |

V — количество вершин, E — количество рёбер, deg(v) — степень вершины. В программах используется матрица смежности. Оценки времени обходов приведены для худшего случая. Дополнительная память рекурсивного DFS, BFS и поиска мостов составляет O(V), а итеративного DFS в данной реализации — до O(V²), поскольку вершины отмечаются при извлечении из стека и могут добавляться повторно.

## 3. Ход работы

### 3.1. Представление графа

**Файл `part1.cpp`**

![Задание](/lab_11_2sem/images/task1.png)

![Задание](/lab_11_2sem/images/variant1.png)
```cpp
#include <iostream>
#include <vector>
using namespace std;

class Graph {
    vector<vector<int>> adj;
public:
    Graph(int n) : adj(n, vector<int>(n, 0)) {}

    // Добавление ребра
    void addEdge(int u, int v) {
        adj[u][v] = adj[v][u] = 1;
    }

    // Удаление ребра
    void removeEdge(int u, int v) {
        adj[u][v] = adj[v][u] = 0;
    }

    void print() {
        if (adj.empty()) cout << "Граф пуст\n";
        for (auto& row : adj) {
            for (int x : row) cout << x << " ";
            cout << endl;
        }
    }
};

int main() {
    Graph g(5);
    g.addEdge(0, 1);
    g.addEdge(0, 2);
    g.addEdge(1, 2);
    g.addEdge(2, 3);
    g.addEdge(3, 4);
    cout << "Матрица смежности:\n";
    g.print();
    g.removeEdge(2, 3);
    cout << "После удаления ребра 2-3:\n";
    g.print();
}
```

**Результат выполнения:**

![Терминал](/lab_11_2sem/images/terminal1.png)

### 3.2. Обходы DFS и BFS. Поиск мостов

**Файл `part2.cpp`**

![Задание](/lab_11_2sem/images/task2.png)

![Задание](/lab_11_2sem/images/variant2.png)

```cpp
#include <iostream>
#include <vector>
#include <queue>
#include <stack>
#include <algorithm>
using namespace std;

// Рекурсивный обход в глубину
void DFS(const vector<vector<int>>& adj, int v, vector<bool>& visited) {
    visited[v] = true;
    cout << v << " ";
    for (int u = 0; u < (int)adj.size(); u++)
        if (adj[v][u] && !visited[u]) DFS(adj, u, visited);
}

void DFS_iterative(const vector<vector<int>>& adj, int start) {
    vector<bool> visited(adj.size(), false);
    stack<int> st;
    st.push(start);
    while (!st.empty()) {
        int v = st.top();
        st.pop();
        if (visited[v]) continue;
        visited[v] = true;
        cout << v << " ";
        for (int u = (int)adj.size() - 1; u >= 0; u--)
            if (adj[v][u] && !visited[u]) st.push(u);
    }
}

// Обход в ширину
void BFS(const vector<vector<int>>& adj, int start) {
    vector<bool> visited(adj.size(), false);
    queue<int> q;
    q.push(start);
    visited[start] = true;
    while (!q.empty()) {
        int v = q.front();
        q.pop();
        cout << v << " ";
        for (int u = 0; u < (int)adj.size(); u++) {
            if (adj[v][u] && !visited[u]) {
                visited[u] = true;
                q.push(u);
            }
        }
    }
}

// Поиск мостов по времени входа и достижимости предков
void bridges(const vector<vector<int>>& adj, int v, int parent,
             vector<int>& tin, vector<int>& low, int& timer, int& count) {
    tin[v] = low[v] = timer++;
    for (int u = 0; u < (int)adj.size(); u++) {
        if (!adj[v][u] || u == parent) continue;
        if (tin[u] != -1) {
            low[v] = min(low[v], tin[u]);
        } else {
            bridges(adj, u, v, tin, low, timer, count);
            low[v] = min(low[v], low[u]);
            if (low[u] > tin[v]) {
                cout << v << " - " << u << endl;
                count++;
            }
        }
    }
}

int main() {
    vector<vector<int>> adj = {
        {0,1,1,0,0},
        {1,0,1,0,0},
        {1,1,0,1,0},
        {0,0,1,0,1},
        {0,0,0,1,0}
    };
    if (adj.empty()) return 0;
    int n = adj.size();
    vector<bool> visited(n, false);
    cout << "DFS: ";
    DFS(adj, 0, visited);
    cout << "\nИтеративный DFS: ";
    DFS_iterative(adj, 0);
    cout << "\nBFS: ";
    BFS(adj, 0);
    cout << "\nМосты:\n";
    vector<int> tin(n, -1), low(n);
    int timer = 0, count = 0;
    for (int v = 0; v < n; v++)
        if (tin[v] == -1) bridges(adj, v, -1, tin, low, timer, count);
    cout << "Количество мостов: " << count << endl;
}
```

**Результат выполнения:**

![Терминал](/lab_11_2sem/images/terminal2.png)

### 3.3. Применение обходов

**Файл `part3.cpp`**

![Задание](/lab_11_2sem/images/task3.png)

```cpp
#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

void DFS(const vector<vector<int>>& adj, int v, vector<bool>& visited) {
    visited[v] = true;
    cout << v << " ";
    for (int u = 0; u < (int)adj.size(); u++)
        if (adj[v][u] && !visited[u]) DFS(adj, u, visited);
}

void BFS(const vector<vector<int>>& adj, int start) {
    vector<bool> visited(adj.size(), false);
    queue<int> q;
    q.push(start);
    visited[start] = true;
    while (!q.empty()) {
        int v = q.front();
        q.pop();
        cout << v << " ";
        for (int u = 0; u < (int)adj.size(); u++) {
            if (adj[v][u] && !visited[u]) {
                visited[u] = true;
                q.push(u);
            }
        }
    }
}

// Вывод всех компонент связности
void components(const vector<vector<int>>& adj) {
    vector<bool> visited(adj.size(), false);
    int count = 0;
    for (int v = 0; v < (int)adj.size(); v++) {
        if (!visited[v]) {
            cout << "Компонента " << ++count << ": ";
            DFS(adj, v, visited);
            cout << endl;
        }
    }
    cout << "Всего компонент: " << count << endl;
}

// Поиск кратчайшего пути с помощью BFS
void shortestPath(const vector<vector<int>>& adj, int start, int end) {
    vector<int> dist(adj.size(), -1), prev(adj.size(), -1);
    queue<int> q;
    q.push(start);
    dist[start] = 0;
    while (!q.empty()) {
        int v = q.front();
        q.pop();
        if (v == end) break;
        for (int u = 0; u < (int)adj.size(); u++) {
            if (adj[v][u] && dist[u] == -1) {
                dist[u] = dist[v] + 1;
                prev[u] = v;
                q.push(u);
            }
        }
    }
    if (dist[end] == -1) {
        cout << "Путь не существует\n";
        return;
    }
    vector<int> path;
    for (int v = end; v != -1; v = prev[v]) path.push_back(v);
    reverse(path.begin(), path.end());
    cout << "Кратчайший путь: ";
    for (int v : path) cout << v << " ";
    cout << "\nДлина пути: " << dist[end] << endl;
}

int main() {
    int n, m;
    cout << "Введите количество вершин и рёбер: ";
    if (!(cin >> n >> m) || n <= 0 || m < 0) {
        cout << "Пустой граф или неверные данные\n";
        return 0;
    }
    vector<vector<int>> adj(n, vector<int>(n, 0));
    cout << "Введите рёбра (от 0 до " << n - 1 << "):\n";
    for (int i = 0; i < m; i++) {
        int u, v;
        if (!(cin >> u >> v) || u < 0 || u >= n || v < 0 || v >= n) return 0;
        adj[u][v] = adj[v][u] = 1;
    }
    int start, end;
    cout << "Введите начальную и конечную вершины: ";
    if (!(cin >> start >> end) || start < 0 || start >= n || end < 0 || end >= n) return 0;
    vector<bool> visited(n, false);
    cout << "DFS: ";
    DFS(adj, start, visited);
    cout << "\nBFS: ";
    BFS(adj, start);
    cout << endl;
    components(adj);
    shortestPath(adj, start, end);
}
```

**Результат выполнения:**

![Терминал](/lab_11_2sem/images/terminal3.png)

## 4. Контрольные вопросы

1. **Что такое граф? Из каких элементов он состоит?**  
   Граф состоит из вершин и соединяющих их рёбер.

2. **Чем отличается ориентированный граф от неориентированного?**  
   В ориентированном графе рёбра имеют направление, в неориентированном — нет.

3. **Что такое матрица смежности? Каковы её достоинства и недостатки?**  
   Это квадратная матрица связей между вершинами. Проверка ребра занимает O(1), но требуется O(V²) памяти.

4. **Что такое список смежности? Каковы его достоинства и недостатки?**  
   Это список соседей каждой вершины. Экономит память в разреженных графах, но проверка ребра требует перебора соседей.

5. **В каких случаях лучше использовать матрицу смежности, а в каких — список смежности?**  
   Матрицу — для плотных графов, список — для разреженных.

6. **Какова сложность проверки наличия ребра в матрице смежности? В списке смежности?**  
   O(1) и O(deg(v)) соответственно.

7. **Какова сложность перебора всех соседей вершины в матрице смежности? В списке смежности?**  
   O(V) и O(deg(v)) соответственно.

8. **Что такое поиск в глубину (DFS)? Как он работает?**  
   Алгоритм посещает вершины в глубину, возвращаясь назад при достижении тупика.

9. **Какие задачи решаются с помощью DFS?**  
   Поиск компонент связности, циклов, мостов и точек сочленения.

10. **Что такое поиск в ширину (BFS)? Как он работает?**  
    Алгоритм обходит вершины по уровням с помощью очереди.

11. **Какие задачи решаются с помощью BFS?**  
    Поиск кратчайших путей в невзвешенных графах, расстояний и компонент связности.

12. **В чём отличие рекурсивной реализации DFS от итеративной?**  
    Рекурсивная использует стек вызовов, итеративная — явный стек.

13. **Почему BFS находит кратчайший путь в невзвешенном графе, а DFS — нет?**  
    BFS посещает вершины в порядке увеличения расстояния от начальной вершины. DFS такого порядка не гарантирует.

14. **Как найти компоненты связности графа с помощью DFS?**  
    Запускать DFS из каждой ещё не посещённой вершины. Каждый запуск выделяет отдельную компоненту.

15. **Как проверить наличие цикла в графе с помощью DFS?**  
    В неориентированном графе цикл обнаруживается при переходе к посещённой вершине, не являющейся родителем текущей. В ориентированном — при переходе к вершине, находящейся в текущем стеке рекурсии.

## 5. Вывод

В ходе работы реализованы матрица смежности, обходы DFS и BFS, поиск мостов, компонент связности и кратчайшего пути. Изучена сложность алгоритмов при различных способах представления графа.

