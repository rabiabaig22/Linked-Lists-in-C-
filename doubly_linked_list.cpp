#include <iostream>
using namespace std;

struct Node {
    int data; Node *prev, *next;
    Node(int x) : data(x), prev(nullptr), next(nullptr) {}
};

class DoublyList {
    Node* head = nullptr;
public:
    void insertEnd(int x) {
        Node* n = new Node(x);
        if (!head) { head = n; return; }
        Node* p = head;
        while (p->next) p = p->next;
        p->next = n; n->prev = p;
    }
    void deleteValue(int x) {
        Node* p = head;
        while (p && p->data != x) p = p->next;
        if (!p) return;
        if (p->prev) p->prev->next = p->next; else head = p->next;
        if (p->next) p->next->prev = p->prev;
        delete p;
    }
    void displayForward() const {
        for (Node* p = head; p; p = p->next) cout << p->data << " <-> ";
        cout << "NULL\n";
    }
    ~DoublyList() {
        while (head) { Node* t = head; head = head->next; delete t; }
    }
};

int main() {
    DoublyList list;
    list.insertEnd(10); list.insertEnd(20); list.insertEnd(30);
    list.displayForward();
    list.deleteValue(20);
    list.displayForward();
}
