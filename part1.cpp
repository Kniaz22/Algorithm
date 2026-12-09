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
