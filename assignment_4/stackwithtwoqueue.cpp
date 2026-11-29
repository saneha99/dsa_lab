#include <iostream>
#include <queue>
using namespace std;

class Stack {
    queue<int> q1, q2;

public:

    void push(int value) {

        q2.push(value);

        while (!q1.empty()) {
            q2.push(q1.front());
            q1.pop();
        }

        swap(q1, q2);
    }

    void pop() {

        if (q1.empty()) {
            cout << "Stack is Empty\n";
            return;
        }

        cout << q1.front() << " popped\n";
        q1.pop();
    }

    void top() {

        if (q1.empty()) {
            cout << "Stack is Empty\n";
            return;
        }

        cout << "Top element: " << q1.front() << endl;
    }

    bool isEmpty() {
        return q1.empty();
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