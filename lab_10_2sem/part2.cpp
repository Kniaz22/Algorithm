#include <iostream>
#include <string>
#include <map>
using namespace std;

struct Trie {
    map<char, Trie> children;
    int count = 0;

    // Каждая вставка увеличивает частоту слова
    void insert(const string& word) {
        Trie* p = this;
        for (char c : word) p = &p->children[c];
        p->count++;
    }

    // Возвращаем число вхождений, 0 означает отсутствие слова
    int search(const string& word) const {
        const Trie* p = this;
        for (char c : word) {
            auto it = p->children.find(c);
            if (it == p->children.end()) return 0;
            p = &it->second;
        }
        return p->count;
    }

    // Удаляем одно вхождение и освобождаем ненужные ветви
    bool remove(const string& word, size_t i = 0) {
        if (i == word.size()) {
            if (count == 0) return false;
            count--;
            return true;
        }
        auto it = children.find(word[i]);
        if (it == children.end() || !it->second.remove(word, i + 1)) return false;
        if (it->second.count == 0 && it->second.children.empty()) children.erase(it);
        return true;
    }
};

int main() {
    Trie trie;
    for (string word : {"cat", "car", "cat", "dog", "cat", "car"}) trie.insert(word);
    for (string word : {"cat", "car", "dog", "bird"})
        cout << word << ": " << trie.search(word) << '\n';
    trie.remove("cat");
    cout << "cat after removal: " << trie.search("cat") << '\n';
    trie.remove("dog");
    cout << "dog after removal: " << trie.search("dog") << '\n';
}
