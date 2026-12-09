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
