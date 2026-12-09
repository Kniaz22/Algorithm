#include <iostream>
#include <algorithm>
#include <vector>
#include <numeric>
#include <random>
#include <chrono>
#include <iomanip>

using namespace std;

struct Node {
    int key, h = 1;
    Node *left = nullptr, *right = nullptr;
    Node(int k) : key(k) {}
    ~Node() { delete left; delete right; }
};

int height(Node* n) { return n ? n->h : 0; }
int factor(Node* n) { return height(n->left) - height(n->right); }
void update(Node* n) { n->h = 1 + max(height(n->left), height(n->right)); }

// Правый поворот
Node* rightRotate(Node* y) {
    Node* x = y->left;
    y->left = x->right;
    x->right = y;
    update(y); update(x);
    return x;
}

// Левый поворот
Node* leftRotate(Node* x) {
    Node* y = x->right;
    x->right = y->left;
    y->left = x;
    update(x); update(y);
    return y;
}

Node* balance(Node* n) {
    update(n);
    if (factor(n) > 1) {
        if (factor(n->left) < 0) n->left = leftRotate(n->left);
        return rightRotate(n);
    }
    if (factor(n) < -1) {
        if (factor(n->right) > 0) n->right = rightRotate(n->right);
        return leftRotate(n);
    }
    return n;
}

Node* insertAVL(Node* n, int key) {
    if (!n) return new Node(key);
    if (key < n->key) n->left = insertAVL(n->left, key);
    else if (key > n->key) n->right = insertAVL(n->right, key);
    return balance(n);
}

bool search(Node* n, int key) {
    while (n) {
        if (key == n->key) return true;
        n = key < n->key ? n->left : n->right;
    }
    return false;
}


// Вставка в обычное BST без балансировки
Node* insertBST(Node* root, int key) {
    if (!root) return new Node(key);
    Node* current = root;
    while (true) {
        if (key == current->key) return root;
        if (key < current->key) {
            if (!current->left) {
                current->left = new Node(key);
                return root;
            }
            current = current->left;
        } else {
            if (!current->right) {
                current->right = new Node(key);
                return root;
            }
            current = current->right;
        }
    }
}

int main() {
    using Clock = chrono::steady_clock;
    // Одинаковые данные для обоих деревьев
    mt19937 gen(42);
    cout << left << setw(8) << "N" << setw(12) << "Data"
         << setw(15) << "AVL insert" << setw(15) << "BST insert"
         << setw(15) << "AVL search" << setw(15) << "BST search" << '\n';
    cout << "Time in microseconds\n";
    for (int n : {1000, 5000, 10000}) {
        for (bool sorted : {false, true}) {
            vector<int> a(n);
            iota(a.begin(), a.end(), 1);
            if (!sorted) shuffle(a.begin(), a.end(), gen);
            Node *avl = nullptr, *bst = nullptr;
            // Измеряем время вставки в AVL и BST
            auto t1 = Clock::now();
            for (int k : a) avl = insertAVL(avl, k);
            auto t2 = Clock::now();
            for (int k : a) bst = insertBST(bst, k);
            auto t3 = Clock::now();
            // Измеряем время поиска в обоих деревьях
            // Счётчик не позволяет оптимизатору убрать поиск
            volatile int found = 0;
            for (int k : a) found += search(avl, k);
            auto t4 = Clock::now();
            for (int k : a) found += search(bst, k);
            auto t5 = Clock::now();
            cout << setw(8) << n << setw(12) << (sorted ? "sorted" : "random")
                 << setw(15) << chrono::duration_cast<chrono::microseconds>(t2-t1).count()
                 << setw(15) << chrono::duration_cast<chrono::microseconds>(t3-t2).count()
                 << setw(15) << chrono::duration_cast<chrono::microseconds>(t4-t3).count()
                 << setw(15) << chrono::duration_cast<chrono::microseconds>(t5-t4).count() << '\n';
            if (found != 2*n) return 1;
            delete avl;
            // Освобождаем вырожденное BST без глубокой рекурсии
            vector<Node*> nodes{bst};
            while (!nodes.empty()) {
                Node* p = nodes.back(); nodes.pop_back();
                if (p->left) nodes.push_back(p->left);
                if (p->right) nodes.push_back(p->right);
                p->left = p->right = nullptr;
                delete p;
            }
        }
    }
}
