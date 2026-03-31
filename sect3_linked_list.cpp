#include <iostream>

using namespace std;

class Node{
    int data;
    Node *next;
public:
    Node(int data = 0) {
        this->data = data;
        this->next = nullptr;
    }

    Node(const Node &n) {
        this->data = n.data;
        this->next = nullptr;
    }

    ~Node() {
        this->next = nullptr;
    }
    friend class LinkedList;
};

class LinkedList {
    Node head;
public:
    LinkedList():head() {}

    void headInsert(const Node &n) {
        Node *newNode = new Node(n);
        newNode->next = this->head.next;
        this->head.next = newNode;
    }

    bool headDelete(int &data) {
        if (this->head.next == nullptr)
            return false;
        data = this->head.next->data;
        Node *toDel = this->head.next;
        this->head.next = toDel->next;
        toDel->next = nullptr;
        delete toDel;
        return true;
    }

    void tailInsert(const Node &n) {
        Node *p = &this->head;
        while (p->next != nullptr) {
            p = p->next;
        }
        Node *newNode = new Node(n);
        p->next = newNode;
    }

    bool tailDelete(int &data) {
        if (this->head.next == nullptr)
            return false;
        Node *p = &this->head;
        while (p->next->next != nullptr) {
            p = p->next;
        }
        Node *toDel = p->next;
        data = toDel->data;
        p->next = nullptr;
        delete toDel;
        return true;
    }

    ~LinkedList() {
        int data;
        while (headDelete(data)) {
            cout << "deleted: " << data << endl;
        }
    }

    void print() const {
        Node *p = this->head.next;
        while (p->next != nullptr) {
            cout << p->data << " ";
            p = p->next;
        }
        cout << p->data << endl;
    }
};

int main() {
    // Test tail
    LinkedList list0;
    for (int i = 0; i < 10; i++) {
        Node tmp(i);
        list0.tailInsert(tmp);
    }
    list0.print();
    int data;
    while (list0.tailDelete(data)) {
        cout << "deleted " << data << endl;
    }

    // Test head
    LinkedList list1;
    for (int i = 0; i < 10; i++) {
        Node tmp(i);
        list1.headInsert(tmp);
    }
    list1.print();
    return 0;
}






