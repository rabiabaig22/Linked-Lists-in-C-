#include <iostream>
using namespace std;

struct Node { int data; Node *prev, *next; Node(int x): data(x), prev(this), next(this) {} };

class CircularDoublyList {
    Node* head = nullptr;
public:
    void insertEnd(int x) {
        Node* n = new Node(x);
        if (!head) { head = n; return; }
        Node* tail = head->prev;
        n->prev = tail; n->next = head;
        tail->next = n; head->prev = n;
    }
    void deleteValue(int x) {
        if (!head) return;
        Node* p = head;
        do {
            if (p->data == x) {
                if (p->next == p) head = nullptr;
                else {
                    p->prev->next = p->next; p->next->prev = p->prev;
                    if (p == head) head = p->next;
                }
                delete p; return;
            }
            p = p->next;
        } while (p != head);
    }
    void display() const {
        if (!head) { cout << "Empty\n"; return; }
        Node* p = head;
        do { cout << p->data << " <-> "; p = p->next; } while (p != head);
        cout << "(circular)\n";
    }
    ~CircularDoublyList() {
        if (!head) return;
        Node* p = head->next;
        while (p != head) { Node* t = p; p = p->next; delete t; }
        delete head;
    }
};

int main() {
    CircularDoublyList list;
    list.insertEnd(1); list.insertEnd(2); list.insertEnd(3);
    list.display(); list.deleteValue(2); list.display();
}
