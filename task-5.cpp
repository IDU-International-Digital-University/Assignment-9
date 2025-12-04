#include <iostream>
using namespace std;

class Node {
public:
    int data;
    Node* next;

    Node(int val) {
        data = val;
        next = nullptr;
    }
};

class SinglyLinkedList {
private:
    Node* head;

public:
    SinglyLinkedList() {
        head = nullptr;
    }

    Node* getHead() {
        return head;
    }

    void setHead(Node* h) {
        head = h;
    }

    void insertAtTail(int val) {
        Node* newNode = new Node(val);
        if (!head) {
            head = newNode;
            return;
        }

        Node* temp = head;
        while (temp->next != nullptr) temp = temp->next;
        temp->next = newNode;
    }

    void display() {
        Node* temp = head;
        while (temp != nullptr) {
            cout << temp->data << " -> ";
            temp = temp->next;
        }
        cout << "NULL\n";
    }
};

SinglyLinkedList mergeSortedLists(SinglyLinkedList& list1, SinglyLinkedList& list2) {
    SinglyLinkedList result;

    Node* p1 = list1.getHead();
    Node* p2 = list2.getHead();

    Node* dummy = new Node(-1);
    Node* tail = dummy;

    while (p1 != nullptr && p2 != nullptr) {
        if (p1->data <= p2->data) {
            tail->next = p1;
            p1 = p1->next;
        } else {
            tail->next = p2;
            p2 = p2->next;
        }
        tail = tail->next;
    }

    if (p1 != nullptr) tail->next = p1;
    if (p2 != nullptr) tail->next = p2;

    result.setHead(dummy->next);

    delete dummy;
    return result;
}

int main() {
    SinglyLinkedList list1;
    SinglyLinkedList list2;

    list1.insertAtTail(1);
    list1.insertAtTail(3);
    list1.insertAtTail(5);

    list2.insertAtTail(2);
    list2.insertAtTail(4);
    list2.insertAtTail(6);
    list2.insertAtTail(8);

    cout << "List 1: ";
    list1.display();

    cout << "List 2: ";
    list2.display();

    SinglyLinkedList merged = mergeSortedLists(list1, list2);

    cout << "Merged List: ";
    merged.display();

    return 0;
}
