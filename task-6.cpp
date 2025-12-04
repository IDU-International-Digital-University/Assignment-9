#include <iostream>
using namespace std;

class DNode {
public:
    int data;
    DNode* next;
    DNode* prev;

    DNode(int val) {
        data = val;
        next = nullptr;
        prev = nullptr;
    }
};

class DoublyLinkedList {
private:
    DNode* head;
    DNode* tail;

public:
    DoublyLinkedList() {
        head = nullptr;
        tail = nullptr;
    }

    void insertAtHead(int val) {
        DNode* newNode = new DNode(val);
        if (!head) {
            head = tail = newNode;
            return;
        }
        newNode->next = head;
        head->prev = newNode;
        head = newNode;
    }

    void insertAtTail(int val) {
        DNode* newNode = new DNode(val);
        if (!tail) {
            head = tail = newNode;
            return;
        }
        tail->next = newNode;
        newNode->prev = tail;
        tail = newNode;
    }

    void insertAtPosition(int val, int pos) {
        if (pos <= 1) {
            insertAtHead(val);
            return;
        }

        DNode* newNode = new DNode(val);
        DNode* temp = head;

        for (int i = 1; i < pos - 1 && temp != nullptr; i++) {
            temp = temp->next;
        }

        if (temp == nullptr || temp->next == nullptr) {
            insertAtTail(val);
            return;
        }

        newNode->next = temp->next;
        newNode->prev = temp;
        temp->next->prev = newNode;
        temp->next = newNode;
    }

    void deleteNode(int val) {
        if (!head) return;

        if (head->data == val) {
            DNode* del = head;
            head = head->next;
            if (head) head->prev = nullptr;
            else tail = nullptr;
            delete del;
            return;
        }

        DNode* temp = head;
        while (temp && temp->data != val) {
            temp = temp->next;
        }

        if (!temp) return;

        if (temp->next) temp->next->prev = temp->prev;
        else tail = temp->prev;

        if (temp->prev) temp->prev->next = temp->next;

        delete temp;
    }

    void displayForward() {
        DNode* temp = head;
        while (temp) {
            cout << temp->data << " <-> ";
            temp = temp->next;
        }
        cout << "NULL\n";
    }

    void displayBackward() {
        DNode* temp = tail;
        while (temp) {
            cout << temp->data << " <-> ";
            temp = temp->prev;
        }
        cout << "NULL\n";
    }
};

int main() {
    DoublyLinkedList list;

    list.insertAtHead(20);
    list.insertAtHead(10);
    list.insertAtTail(30);
    list.insertAtTail(40);
    list.insertAtPosition(25, 3);

    cout << "Forward: ";
    list.displayForward();

    cout << "Backward: ";
    list.displayBackward();

    list.deleteNode(30);

    cout << "After deleting 30 forward: ";
    list.displayForward();

    cout << "After deleting 30 backward: ";
    list.displayBackward();

    return 0;
}
