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
