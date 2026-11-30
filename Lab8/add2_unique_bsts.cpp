#include <iostream>
#include <queue>
#include <vector>
using namespace std;

struct Node {
    int data;
    Node *left, *right;
};

Node* newNode(int v) {
    Node* n = new Node;
    n->data = v; n->left = n->right = nullptr;
    return n;
}

/* Returns all BSTs using values lo..hi. */
vector<Node*> generate(int lo, int hi) {
    vector<Node*> res;
    if (lo > hi) {                               /* empty tree */
        res.push_back(nullptr);
        return res;
    }
    for (int root = lo; root <= hi; root++) {    /* try every value as the root */
        vector<Node*> L = generate(lo, root - 1);
        vector<Node*> R = generate(root + 1, hi);
        for (size_t i = 0; i < L.size(); i++)
            for (size_t j = 0; j < R.size(); j++) {
                Node* r = newNode(root);
                r->left = L[i];
                r->right = R[j];
                res.push_back(r);
            }
    }
    return res;
}

/* Print a tree in level order with "null" for missing children (LeetCode style) */
void printTree(Node* root) {
    queue<Node*> q;
    vector<int> vals, isNull;
    int last = 0;
    q.push(root);
    while (!q.empty()) {
        Node* cur = q.front(); q.pop();
        if (cur == nullptr) { isNull.push_back(1); vals.push_back(0); continue; }
        isNull.push_back(0); vals.push_back(cur->data); last = (int)vals.size() - 1;
        q.push(cur->left);
        q.push(cur->right);
    }
    cout << "[";
    for (int i = 0; i <= last; i++) {            /* drop trailing nulls */
        if (isNull[i]) cout << "null"; else cout << vals[i];
        if (i < last) cout << ",";
    }
    cout << "]";
}

int main() {
    int tests[] = {3, 1};
    for (int t = 0; t < 2; t++) {
        int n = tests[t];
        vector<Node*> trees = generate(1, n);
        int count = (int)trees.size();
        cout << "Input: n = " << n << "\nOutput: [";
        for (int i = 0; i < count; i++) {
            printTree(trees[i]);
            if (i < count - 1) cout << ",";
        }
        cout << "]\nTotal unique BSTs: " << count << "\n\n";
    }
    return 0;
}
