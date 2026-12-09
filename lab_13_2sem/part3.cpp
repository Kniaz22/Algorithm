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
