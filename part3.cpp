#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <iomanip>
#include <limits>
using namespace std;

void printTable(const vector<vector<int>>& dp) {
    for (const auto& row : dp) {
        for (int x : row) cout << setw(5) << x;
        cout << '\n';
    }
}

void knapsack() {
    int n, W;
    cout << "Number of items and capacity: ";
    if (!(cin >> n >> W) || n < 0 || W < 0) return;
    vector<int> weights(n), values(n);
    for (int i = 0; i < n; i++) {
        cout << "Item " << i << " (weight, value): ";
        if (!(cin >> weights[i] >> values[i]) || weights[i] <= 0 || values[i] < 0) return;
    }
    vector<vector<int>> dp(n+1, vector<int>(W+1, 0));
    // Заполнение таблицы для обычного рюкзака 0/1.
    for (int i = 1; i <= n; i++) {
        for (int w = 0; w <= W; w++) {
            dp[i][w] = dp[i-1][w];
            if (weights[i-1] <= w)
                dp[i][w] = max(dp[i][w], dp[i-1][w-weights[i-1]] + values[i-1]);
        }
    }
    vector<int> selected;
    int w = W;
    for (int i = n; i > 0; i--) {
        if (dp[i][w] != dp[i-1][w]) {
            selected.push_back(i-1);
            w -= weights[i-1];
        }
    }
    reverse(selected.begin(), selected.end());
    cout << "DP table:\n";
    printTable(dp);
    cout << "Maximum value: " << dp[n][W] << "\nSelected items: ";
    for (int i : selected) cout << i << ' ';
    cout << "\nTotal weight: " << W-w << '\n';
}

void lcs() {
    string a, b;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "First string: "; getline(cin, a);
    cout << "Second string: "; getline(cin, b);
    int m = a.size(), n = b.size();
    vector<vector<int>> dp(m+1, vector<int>(n+1, 0));
    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            if (a[i-1] == b[j-1]) dp[i][j] = dp[i-1][j-1]+1;
            else dp[i][j] = max(dp[i-1][j], dp[i][j-1]);
        }
    }
    // Восстановление строки с конца таблицы.
    string result;
    int i = m, j = n;
    while (i > 0 && j > 0) {
        if (a[i-1] == b[j-1]) {
            result += a[i-1]; i--; j--;
        } else if (dp[i-1][j] > dp[i][j-1]) i--;
        else j--;
    }
    reverse(result.begin(), result.end());
    cout << "DP table:\n";
    printTable(dp);
    cout << "Length: " << dp[m][n] << "\nLCS: " << result << '\n';
}

int main() {
    knapsack();
    if (cin) lcs();
}
