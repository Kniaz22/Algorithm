#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <iterator>

using namespace std;

// Вычисление префикс-функции
vector<int> prefixFunction(const string& pattern) {
    vector<int> pi(pattern.size(), 0);
    for (int i = 1; i < (int)pattern.size(); i++) {
        int j = pi[i - 1];
        while (j > 0 && pattern[i] != pattern[j]) {
            j = pi[j - 1];
        }
        if (pattern[i] == pattern[j]) j++;
        pi[i] = j;
    }
    return pi;
}

// Поиск всех вхождений, включая перекрывающиеся
vector<int> kmpSearch(const string& text, const string& pattern) {
    vector<int> positions;
    if (pattern.empty()) return positions;
    vector<int> pi = prefixFunction(pattern);
    int j = 0;
    int m = pattern.size();
    for (int i = 0; i < (int)text.size(); i++) {
        while (j > 0 && text[i] != pattern[j]) {
            j = pi[j - 1];
        }
        if (text[i] == pattern[j]) j++;
        if (j == m) {
            positions.push_back(i - m + 1);
            j = pi[j - 1];
        }
    }
    return positions;
}

int main() {
    ifstream file("text.txt", ios::binary);
    if (!file) {
        cout << "Could not open text.txt\n";
        return 1;
    }
    // Чтение всего файла с сохранением переносов строк
    string text((istreambuf_iterator<char>(file)), istreambuf_iterator<char>());
    string pattern;
    cout << "Enter pattern: ";
    getline(cin, pattern);
    if (pattern.empty()) {
        cout << "Pattern must not be empty\n";
        return 1;
    }
    cout << "Prefix function: ";
    for (int x : prefixFunction(pattern)) cout << x << " ";
    cout << "\nMatch positions: ";
    vector<int> positions = kmpSearch(text, pattern);
    if (positions.empty()) cout << "not found";
    for (int pos : positions) cout << pos << " ";
    cout << "\nCount: " << positions.size() << endl;
    return 0;
}
