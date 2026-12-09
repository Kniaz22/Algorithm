#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip>
using namespace std;
const int INF = 1000000000;

void floydWarshall(vector<vector<int>>& dist, vector<vector<int>>& next) {
    int V = dist.size();
    // Проверяем пути через каждую промежуточную вершину
    for (int k = 0; k < V; k++)
        for (int i = 0; i < V; i++)
            for (int j = 0; j < V; j++)
                if (dist[i][k] != INF && dist[k][j] != INF &&
                    dist[i][k] + dist[k][j] < dist[i][j]) {
                    dist[i][j] = dist[i][k] + dist[k][j];
                    next[i][j] = next[i][k];
                }
}

int main() {
    // INF означает отсутствие ребра; граф ориентированный
    vector<vector<int>> dist = {
        {0, 3, 8, INF, INF},
        {INF, 0, 2, 7, INF},
        {INF, INF, 0, 1, INF},
        {INF, INF, INF, 0, INF},
        {INF, INF, INF, 4, 0}
    };
    int V = dist.size();
    vector<vector<int>> next(V, vector<int>(V, -1));
    for (int i = 0; i < V; i++)
        for (int j = 0; j < V; j++)
            if (dist[i][j] != INF) next[i][j] = j;
    floydWarshall(dist, next);
    cout << "Матрица кратчайших расстояний:\n";
    for (auto& row : dist) {
        for (int d : row) {
            if (d == INF) cout << setw(5) << "INF";
            else cout << setw(5) << d;
        }
        cout << '\n';
    }
    // Транзитивное замыкание: 1, если вершина достижима
    cout << "Транзитивное замыкание:\n";
    for (auto& row : dist) {
        for (int d : row) cout << (d != INF) << ' ';
        cout << '\n';
    }
    int u = 0, v = 3;
    cout << "Кратчайший путь 0 -> 3: ";
    if (next[u][v] == -1) cout << "Нет пути";
    else {
        cout << u;
        while (u != v) {
            u = next[u][v];
            cout << " -> " << u;
        }
    }
    cout << '\n';
}
