#include <iostream>
#include <queue>
using namespace std;

class Stack {
    queue<int> q;

public:

    void push(int value) {

        q.push(value);

        int size = q.size();

        for (int i = 0; i < size - 1; i++) {
            q.push(q.front());
            q.pop();
        }
    }

    void pop() {

        if (q.empty()) {
            cout << "Stack is Empty\n";
            return;
        }

        cout << q.front() << " popped\n";
        q.pop();
    }

    void top() {

        if (q.empty()) {
            cout << "Stack is Empty\n";
            return;
        }

        cout << "Top element: " << q.front() << endl;
    }

    bool isEmpty() {
        return q.empty();
    }
};

int main() {

    Stack s;

    s.push(10);
    s.push(20);
    s.push(30);

    s.top();

    s.pop();

    s.top();

    return 0;
}