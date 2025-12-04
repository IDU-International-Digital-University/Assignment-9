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

    Node* findMiddleTwoPass() {
        if (!head) return nullptr;

        int length = 0;
        Node* temp = head;
        while (temp != nullptr) {
            length++;
            temp = temp->next;
        }

        int middleIndex = length / 2;

        temp = head;
        for (int i = 0; i < middleIndex; i++)
            temp = temp->next;

        return temp;
    }

    Node* findMiddleSinglePass() {
        if (!head) return nullptr;

        Node* slow = head;
        Node* fast = head;

        while (fast != nullptr && fast->next != nullptr) {
            slow = slow->next;        
            fast = fast->next->next;  
        }

        return slow;
    }
};

int main() {
    SinglyLinkedList list;

    list.insertAtTail(10);
    list.insertAtTail(20);
    list.insertAtTail(30);
    list.insertAtTail(40);
    list.insertAtTail(50);

    cout << "List: ";
    list.display();

    Node* mid1 = list.findMiddleTwoPass();
    cout << "Middle (Two-pass): " << (mid1 ? mid1->data : -1) << endl;

    Node* mid2 = list.findMiddleSinglePass();
    cout << "Middle (Single-pass): " << (mid2 ? mid2->data : -1) << endl;

    return 0;
}
