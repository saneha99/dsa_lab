#include <iostream>
#include <unordered_set>
using namespace std;

struct Node {
    int data;
    Node *next;
    Node(int v) : data(v), next(nullptr) {}
};

/* Store the address of every visited node; seeing an address twice means a loop */
bool hasLoop(Node *head) {
    unordered_set<Node*> visited;
    while (head != nullptr) {
        if (visited.count(head)) return true;
        visited.insert(head);
        head = head->next;
    }
    return false;
}

int main() {
    Node *n1 = new Node(1), *n2 = new Node(2), *n3 = new Node(3), *n4 = new Node(4);
    n1->next = n2; n2->next = n3; n3->next = n4;
    n4->next = n2;                                       /* 4 -> 2 creates a loop */
    cout << "1 -> 2 -> 3 -> 4 -> 2 (back to node 2)\n";
    cout << "Output: " << (hasLoop(n1) ? "true" : "false") << "\n";

    n4->next = nullptr;
    cout << "1 -> 2 -> 3 -> 4 -> NULL\n";
    cout << "Output: " << (hasLoop(n1) ? "true" : "false") << "\n";
    return 0;
}
