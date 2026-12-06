#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
    Node(int value) : data(value), next(nullptr) {}
};

class SinglyList {
    Node* head = nullptr;
public:
    void insertFront(int x) {
        Node* n = new Node(x); n->next = head; head = n;
    }
    void insertEnd(int x) {
        Node* n = new Node(x);
        if (!head) { head = n; return; }
        Node* cur = head;
        while (cur->next) cur = cur->next;
        cur->next = n;
    }
    void deleteValue(int x) {
        if (!head) return;
        if (head->data == x) { Node* t = head; head = head->next; delete t; return; }
        Node* cur = head;
        while (cur->next && cur->next->data != x) cur = cur->next;
        if (cur->next) { Node* t = cur->next; cur->next = t->next; delete t; }
    }
    void display() const {
        for (Node* cur = head; cur; cur = cur->next) cout << cur->data << " -> ";
        cout << "NULL\n";
    }
    ~SinglyList() {
        while (head) { Node* t = head; head = head->next; delete t; }
    }
};

int main() {
    SinglyList list;
    list.insertEnd(10); list.insertEnd(20); list.insertFront(5);
    list.display();
    list.deleteValue(10);
    list.display();
}
