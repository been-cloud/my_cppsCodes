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

    bool headDelete(int &data) { //引用传参，外面给了一个变量可以把删掉的数据放到这个变量力敏，外面就可以获取这个变量
        if (this->head.next == nullptr)
            return false;
        data = this->head.next->data;//注意：对象访问要用.指针访问要用->
        Node *toDel = this->head.next; //专门指向马上要被删除的节点
        this->head.next = toDel->next; //把要删除的时候节点和后面的链接删掉，然后把头节点接到要删除的节点的下一个节点
        toDel->next = nullptr;//把删除的节点置空
        delete toDel; //记得删除节点！
        return true;
    }

    void tailInsert(const Node &n) { //拷贝构造函数还是用来传递数据的。
        Node *p = &this->head;//头结点是实体经济对象，不是指针，取头结点的地址
        while (p->next != nullptr) {
            p = p->next;
        }
        Node *newNode = new Node(n);
        p->next = newNode;//本来指向nullptr的指针现在指向新节点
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






