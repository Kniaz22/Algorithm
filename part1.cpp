#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    // Предмет B можно взять только вместе с A.
    vector<int> weights = {2, 3, 4, 5};
    vector<int> values = {3, 8, 5, 6};
    int W = 7, n = weights.size();
    vector<vector<int>> dp(n, vector<int>(W + 1, 0));
    // Для пары A, B допустимы три варианта: ничего, A, A+B.
    for (int w = 0; w <= W; w++) {
        if (w >= weights[0]) dp[1][w] = values[0];
        if (w >= weights[0] + weights[1])
            dp[1][w] = max(dp[1][w], values[0] + values[1]);
    }
    // Остальные предметы независимы.
    for (int i = 2; i < n; i++) {
        for (int w = 0; w <= W; w++) {
            dp[i][w] = dp[i-1][w];
            if (w >= weights[i])
                dp[i][w] = max(dp[i][w], dp[i-1][w-weights[i]] + values[i]);
        }
    }
    cout << "Maximum value: " << dp[n-1][W] << '\n';
    vector<int> selected;
    int w = W;
    // Восстановление независимых предметов.
    for (int i = n-1; i >= 2; i--) {
        if (dp[i][w] != dp[i-1][w]) {
            selected.push_back(i);
            w -= weights[i];
        }
    }
    // Восстановление зависимой пары.
    if (w >= weights[0]+weights[1] && dp[1][w] == values[0]+values[1]) {
        selected.push_back(1);
        selected.push_back(0);
    } else if (w >= weights[0] && dp[1][w] == values[0]) {
        selected.push_back(0);
    }
    reverse(selected.begin(), selected.end());
    cout << "Selected items: ";
    for (int i : selected) cout << char('A'+i) << ' ';
    cout << '\n';
}
