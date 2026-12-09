#include <iostream>
#include <vector>
#include <queue>
#include <functional>
#include <random>
#include <utility>
using namespace std;
const int INF = 1000000000;

vector<int> dijkstra(const vector<vector<pair<int,int>>>& adj, int start) {
    vector<int> dist(adj.size(), INF);
    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> q;
    dist[start] = 0;
    q.push({0, start});
    while (!q.empty()) {
        auto [d, u] = q.top();
        q.pop();
        if (d != dist[u]) continue;
        // Релаксация соседних вершин
        for (auto [v, w] : adj[u]) {
            if (d + w < dist[v]) {
                dist[v] = d + w;
                q.push({dist[v], v});
            }
        }
    }
    return dist;
}

int main() {
    const int V = 1000;
    vector<vector<pair<int,int>>> adj(V);
    mt19937 gen(14);
    uniform_int_distribution<int> weight(1, 20);
    // Цепочка и дополнительные рёбра образуют связный разреженный граф
    for (int u = 0; u < V; u++) {
        for (int step : {1, 5}) {
            int v = u + step;
            if (v >= V) continue;
            int w = weight(gen);
            adj[u].push_back({v, w});
            adj[v].push_back({u, w});
        }
    }
    auto dist = dijkstra(adj, 0);
    cout << "Количество вершин: " << V << '\n';
    for (int v = 0; v < V; v++) {
        cout << "0 -> " << v << ": ";
        if (dist[v] == INF) cout << "Недостижима";
        else cout << dist[v];
        cout << '\n';
    }
}
