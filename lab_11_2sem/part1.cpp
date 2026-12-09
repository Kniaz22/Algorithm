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
