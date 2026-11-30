#include <iostream>
#include <unordered_set>
using namespace std;

struct Node {
    int data;
    Node *next;
};

Node *push(Node *head, int v) {                         /* insert at front */
    Node *n = new Node;
    n->data = v; n->next = head;
    return n;
}

Node *build(int a[], int n) {
    Node *head = nullptr;
    for (int i = n - 1; i >= 0; i--) head = push(head, a[i]);
    return head;
}

void printList(Node *h) {
    while (h) { cout << h->data << (h->next ? " -> " : ""); h = h->next; }
    cout << "\n";
}

void solve(Node *h1, Node *h2) {
    Node *uni = nullptr, *inter = nullptr;
    unordered_set<int> hs;
    for (Node *t = h1; t; t = t->next) hs.insert(t->data);         /* hash all of list 1 */
    for (Node *t = h2; t; t = t->next) {
        if (hs.count(t->data)) inter = push(inter, t->data);       /* present in both */
        else uni = push(uni, t->data);                             /* only in list 2 */
    }
    for (Node *t = h1; t; t = t->next) uni = push(uni, t->data);   /* everything from list 1 */
    cout << "Intersection List: "; printList(inter);
    cout << "Union List       : "; printList(uni);
}

int main() {
    int a1[] = {10, 15, 4, 20}, b1[] = {8, 4, 2, 10};
    cout << "head1: 10 -> 15 -> 4 -> 20\nhead2: 8 -> 4 -> 2 -> 10\n";
    solve(build(a1, 4), build(b1, 4));

    int a2[] = {1, 2, 3, 4}, b2[] = {3, 4, 8, 10};
    cout << "\nhead1: 1 -> 2 -> 3 -> 4\nhead2: 3 -> 4 -> 8 -> 10\n";
    solve(build(a2, 4), build(b2, 4));
    return 0;
}
