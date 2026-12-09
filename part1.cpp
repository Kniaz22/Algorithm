#include <iostream>
#include <algorithm>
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

Node* insert(Node* n, int key) {
    if (!n) return new Node(key);
    if (key < n->key) n->left = insert(n->left, key);
    else if (key > n->key) n->right = insert(n->right, key);
    return balance(n);
}

bool search(Node* n, int key) {
    while (n) {
        if (key == n->key) return true;
        n = key < n->key ? n->left : n->right;
    }
    return false;
}

Node* remove(Node* n, int key) {
    if (!n) return nullptr;
    if (key < n->key) n->left = remove(n->left, key);
    else if (key > n->key) n->right = remove(n->right, key);
    else {
        if (!n->left || !n->right) {
            Node* child = n->left ? n->left : n->right;
            n->left = n->right = nullptr;
            delete n;
            return child;
        }
        Node* next = n->right;
        while (next->left) next = next->left;
        n->key = next->key;
        n->right = remove(n->right, next->key);
    }
    return balance(n);
}

// Середина отсортированного массива становится корнем
Node* build(const int a[], int left, int right) {
    if (left > right) return nullptr;
    int mid = left + (right - left) / 2;
    Node* n = new Node(a[mid]);
    n->left = build(a, left, mid - 1);
    n->right = build(a, mid + 1, right);
    update(n);
    return n;
}

// Вывод дерева для демонстрации балансировки
void print(Node* n, int level = 0) {
    if (!n) return;
    print(n->right, level + 1);
    for (int i = 0; i < level; i++) cout << "    ";
    cout << n->key << " (h=" << n->h << ", bf=" << factor(n) << ")\n";
    print(n->left, level + 1);
}

int main() {
    Node* root = nullptr;
    for (int k : {10, 20, 30, 40, 50, 25}) root = insert(root, k);
    cout << "AVL after insertion:\n"; print(root);
    cout << "Search 25: " << search(root, 25) << '\n';
    root = remove(root, 30);
    cout << "After removing 30:\n"; print(root);
    delete root;
    int a[] = {1, 2, 3, 4, 5, 6, 7};
    root = build(a, 0, 6);
    cout << "AVL from sorted array:\n"; print(root);
    delete root;
}
