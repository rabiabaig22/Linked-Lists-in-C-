#include <iostream>
using namespace std;

struct Node { int data; Node* next; Node(int x): data(x), next(nullptr) {} };

class CircularList {
    Node* tail = nullptr;
public:
    void insertEnd(int x) {
        Node* n = new Node(x);
        if (!tail) { tail = n; n->next = n; return; }
        n->next = tail->next; tail->next = n; tail = n;
    }
    void deleteValue(int x) {
        if (!tail) return;
        Node* prev = tail; Node* cur = tail->next;
        do {
            if (cur->data == x) {
                if (cur == prev) tail = nullptr;
                else {
                    prev->next = cur->next;
                    if (cur == tail) tail = prev;
                }
                delete cur; return;
            }
            prev = cur; cur = cur->next;
        } while (cur != tail->next);
    }
    void display() const {
        if (!tail) { cout << "Empty\n"; return; }
        Node* p = tail->next;
        do { cout << p->data << " -> "; p = p->next; } while (p != tail->next);
        cout << "(back to head)\n";
    }
    ~CircularList() {
        if (!tail) return;
        Node* head = tail->next; tail->next = nullptr;
        while (head) { Node* t = head; head = head->next; delete t; }
    }
};

int main() {
    CircularList list;
    list.insertEnd(10); list.insertEnd(20); list.insertEnd(30);
    list.display(); list.deleteValue(20); list.display();
}
