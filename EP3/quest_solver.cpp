#include <iostream>
#include <algorithm>

using namespace std;

class BSTNode {
public:
    int key;
    int height;
    BSTNode *left;
    BSTNode *right;
    BSTNode(int k) : key(k), height(0), left(nullptr), right(nullptr) {}
};

class BST {
public:
    BSTNode *root;
    BST() : root(nullptr) {}

    int h(BSTNode *rt) { return rt ? rt->height : -1; }
    int getbalance(BSTNode *rt) { return rt ? h(rt->left) - h(rt->right) : 0; }

    BSTNode *rightRotate(BSTNode *y) {
        BSTNode *x = y->left;
        BSTNode *T2 = x->right;
        x->right = y;
        y->left = T2;
        y->height = max(h(y->left), h(y->right)) + 1;
        x->height = max(h(x->left), h(x->right)) + 1;
        return x;
    }

    BSTNode *leftRotate(BSTNode *x) {
        BSTNode *y = x->right;
        BSTNode *T2 = y->left;
        y->left = x;
        x->right = T2;
        x->height = max(h(x->left), h(x->right)) + 1;
        y->height = max(h(y->left), h(y->right)) + 1;
        return y;
    }

    BSTNode *inserthelp(BSTNode *rt, int k, bool &printed) {
        if (rt == nullptr) {
            return new BSTNode(k);
        }

        if (k < rt->key) {
            rt->left = inserthelp(rt->left, k, printed);
        } else if (k > rt->key) {
            rt->right = inserthelp(rt->right, k, printed);
        } else {
            return rt;
        }

        rt->height = 1 + max(h(rt->left), h(rt->right));
        int balance = getbalance(rt);

        // Left Left
        if (balance > 1 && k < rt->left->key) {
            if (!printed) {
                cout << "insert " << k << ": " << rt->key << " is unbalanced, R-rotation!\n";
                printed = true;
            }
            return rightRotate(rt);
        }

        // Right Right
        if (balance < -1 && k > rt->right->key) {
            if (!printed) {
                cout << "insert " << k << ": " << rt->key << " is unbalanced, L-rotation!\n";
                printed = true;
            }
            return leftRotate(rt);
        }

        // Left Right
        if (balance > 1 && k > rt->left->key) {
            if (!printed) {
                cout << "insert " << k << ": " << rt->key << " is unbalanced, LR-rotation!\n";
                printed = true;
            }
            rt->left = leftRotate(rt->left);
            return rightRotate(rt);
        }

        // Right Left
        if (balance < -1 && k < rt->right->key) {
            if (!printed) {
                cout << "insert " << k << ": " << rt->key << " is unbalanced, RL-rotation!\n";
                printed = true;
            }
            rt->right = rightRotate(rt->right);
            return leftRotate(rt);
        }

        return rt;
    }

    void insert(int k) {
        bool printed = false;
        root = inserthelp(root, k, printed);
        if (!printed) {
            cout << "insert " << k << ": no rotation!\n";
        }
    }

    void preorder(BSTNode *rt, bool first) {
        if (!rt) return;
        if (first) cout << "preorder:";
        cout << " " << rt->key;
        preorder(rt->left, false);
        preorder(rt->right, false);
    }

    void inorder(BSTNode *rt, bool first) {
        if (!rt) return;
        if (first) cout << "inorder:";
        inorder(rt->left, false);
        cout << " " << rt->key;
        inorder(rt->right, false);
    }

    void postorder(BSTNode *rt, bool first) {
        if (!rt) return;
        if (first) cout << "postorder:";
        postorder(rt->left, false);
        postorder(rt->right, false);
        cout << " " << rt->key;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;
    BST bst;
    for (int i = 0; i < n; ++i) {
        int num; cin >> num;
        bst.insert(num);
    }

    bst.preorder(bst.root, true); cout << "\n";
    bst.inorder(bst.root, true);  cout << "\n";
    bst.postorder(bst.root, true); cout << "\n";
    return 0;
}