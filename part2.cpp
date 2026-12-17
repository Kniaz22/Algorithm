#include <iostream>
#include <list>
#include <vector>
#include <algorithm>
#include <string>
using namespace std;

template <typename T>
list<T> lcs(const list<T>& first, const list<T>& second) {
    // Векторы обеспечивают доступ к элементам по индексу за O(1).
    vector<T> a(first.begin(), first.end()), b(second.begin(), second.end());
    int m = a.size(), n = b.size();
    vector<vector<int>> dp(m+1, vector<int>(n+1, 0));
    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            if (a[i-1] == b[j-1]) dp[i][j] = dp[i-1][j-1]+1;
            else dp[i][j] = max(dp[i-1][j], dp[i][j-1]);
        }
    }
    // Восстановление подпоследовательности.
    list<T> result;
    int i = m, j = n;
    while (i > 0 && j > 0) {
        if (a[i-1] == b[j-1]) {
            result.push_front(a[i-1]);
            i--; j--;
        } else if (dp[i-1][j] > dp[i][j-1]) i--;
        else j--;
    }
    return result;
}

int main() {
    list<int> a = {1, 2, 3, 4, 5}, b = {2, 4, 5, 6};
    auto result = lcs(a, b);
    cout << "Length: " << result.size() << "\nLCS: ";
    for (int x : result) cout << x << ' ';
    cout << '\n';
    list<string> c = {"cat", "dog", "bird"}, d = {"dog", "bird", "fish"};
    auto words = lcs(c, d);
    cout << "Length: " << words.size() << "\nLCS: ";
    for (const string& x : words) cout << x << ' ';
    cout << '\n';
}
