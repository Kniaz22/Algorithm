#include <iostream>
#include <vector>
#include <queue>
#include <functional>
#include <utility>
#include <random>
#include <chrono>
#include <iomanip>
using namespace std;
using namespace chrono;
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

void floydWarshall(vector<vector<int>>& dist) {
    int V = dist.size();
    for (int k = 0; k < V; k++)
        for (int i = 0; i < V; i++)
            for (int j = 0; j < V; j++)
                if (dist[i][k] != INF && dist[k][j] != INF &&
                    dist[i][k] + dist[k][j] < dist[i][j])
                    dist[i][j] = dist[i][k] + dist[k][j];
}

int main() {
    mt19937 gen(14);
    uniform_int_distribution<int> weight(1, 20);
    uniform_int_distribution<int> chance(0, 3);
    for (int V : {10, 20, 50, 100}) {
        vector<vector<pair<int,int>>> adj(V);
        vector<vector<int>> matrix(V, vector<int>(V, INF));
        // Один и тот же случайный граф для обоих алгоритмов
        for (int i = 0; i < V; i++) {
            matrix[i][i] = 0;
            for (int j = i + 1; j < V; j++) {
                if (j != i + 1 && chance(gen) != 0) continue;
                int w = weight(gen);
                adj[i].push_back({j, w});
                adj[j].push_back({i, w});
                matrix[i][j] = matrix[j][i] = w;
            }
        }
        int start = uniform_int_distribution<int>(0, V - 1)(gen);
        double td = 0, tf = 0;
        vector<int> d;
        vector<vector<int>> f;
        // Усредняем 20 запусков, копирование матрицы не измеряем
        for (int r = 0; r < 20; r++) {
            f = matrix;
            auto t = steady_clock::now();
            d = dijkstra(adj, start);
            td += duration<double, micro>(steady_clock::now() - t).count();
            t = steady_clock::now();
            floydWarshall(f);
            tf += duration<double, micro>(steady_clock::now() - t).count();
        }
        if (V == 20) {
            cout << "Стартовая вершина: " << start << '\n';
            cout << "Вершина  Дейкстра  Флойд\n";
            for (int i = 0; i < V; i++)
                cout << setw(7) << i << setw(10) << d[i] << setw(7) << f[start][i] << '\n';
        }
        cout << fixed << setprecision(3);
        cout << "V=" << V << ": Дейкстра " << td/20 << " мкс, Флойд " << tf/20
             << " мкс; совпадение: " << (d == f[start] ? "да" : "нет") << '\n';
    }
}
