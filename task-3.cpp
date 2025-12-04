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
        int counter = 0;
        while (temp != nullptr && counter < 20) {
            cout << temp->data << " -> ";
            temp = temp->next;
            counter++;
        }
        cout << "...\n";
    }
    bool hasCycle() {
        Node* slow = head;
        Node* fast = head;

        while (fast != nullptr && fast->next != nullptr) {
            slow = slow->next;
            fast = fast->next->next;

            if (slow == fast) return true;
        }
        return false;
    }

    Node* detectCycleStart() {
        Node* slow = head;
        Node* fast = head;

        while (fast && fast->next) {
            slow = slow->next;
            fast = fast->next->next;
            if (slow == fast) break;
        }

        if (!fast || !fast->next) return nullptr;

        slow = head;
        while (slow != fast) {
            slow = slow->next;
            fast = fast->next;
        }

        return slow;
    }

    void removeCycle() {
        Node* start = detectCycleStart();
        if (start == nullptr) return;

        Node* temp = start;
        while (temp->next != start) {
            temp = temp->next;
        }

        temp->next = nullptr;
    }

    Node* getHead() { return head; }
};

int main() {
    SinglyLinkedList list;

    list.insertAtTail(1);
    list.insertAtTail(2);
    list.insertAtTail(3);
    list.insertAtTail(4);
    list.insertAtTail(5);

    Node* head = list.getHead();
    Node* node2 = head->next;         
    Node* node5 = head->next->next->next->next;
    node5->next = node2;          

    cout << "Cycle exists? " << (list.hasCycle() ? "YES" : "NO") << endl;

    Node* start = list.detectCycleStart();
    if (start) cout << "Cycle starts at node with value: " << start->data << endl;

    list.removeCycle();

    cout << "Cycle exists after removal? " << (list.hasCycle() ? "YES" : "NO") << endl;

    cout << "List after cycle removal: ";
    list.display();

    return 0;
}
