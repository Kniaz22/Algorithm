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
