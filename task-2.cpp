#include <iostream>
#include <string>
#include <stack>
using namespace std;

class Node
{
public:
    int data;
    Node *next;

    Node(int val)
    {
        data = val;
        next = nullptr;
    }
};

class SinglyLinkedList
{
private:
    Node *head;

public:
    SinglyLinkedList()
    {
        head = nullptr;
    }

    void insertAtHead(int val)
    {
        Node *newNode = new Node(val);
        newNode->next = head;
        head = newNode;
    }

    void insertAtTail(int val)
    {
        Node *newNode = new Node(val);

        if (head == nullptr)
        {
            head = newNode;
            return;
        }

        Node *temp = head;
        while (temp->next != nullptr)
        {
            temp = temp->next;
        }

        temp->next = newNode;
    }

    void display()
    {
        Node *temp = head;
        while (temp != nullptr)
        {
            cout << temp->data << " -> ";
            temp = temp->next;
        }
        cout << "NULL\n";
    }

    bool search(int val)
    {
        Node *temp = head;
        while (temp != nullptr)
        {
            if (temp->data = val)
                return true;
            temp = temp->next;
        }
        return false;
    }

    void deleteNode(int val)
    {
        if (head == nullptr)
            return;

        if (head->data == val)
        {
            Node *toDelete = head;
            head = head->next;
            delete toDelete;
            return;
        }

        Node *temp = head;
        while (temp->next != nullptr && temp->next->data != val)
        {
            temp = temp->next;
        }

        if (temp->next == nullptr)
            return;

        Node *toDelete = temp->next;
        temp->next = temp->next->next;
        delete toDelete;
    }

    void reverseUsingStack()
    {
        if (!head || !head->next)
            return;

        stack<Node *> st;
        Node *temp = head;

        while (temp != nullptr)
        {
            st.push(temp);
            temp = temp->next;
        }

        head = st.top();
        st.pop();

        temp = head;
        while (!st.empty())
        {
            temp->next = st.top();
            st.pop();
            temp = temp->next;
        }

        temp->next = nullptr; // новый хвост
    }
    
    void reverseRecursive(Node* current, Node* prev) {
        if (current == nullptr) {
            head = prev; // prev — последний элемент (новая голова)
            return;
        }

        reverseRecursive(current->next, current);
        current->next = prev;
    }


    void reverseIterative()
        {
            Node *prev = nullptr;
            Node *current = head;
            Node *next = nullptr;

            while (current != nullptr)
            {
                next = current->next; // сохранить следующий
                current->next = prev; // развернуть указатель
                prev = current;       // сместить prev
                current = next;       // перейти дальше
            }

            head = prev; // новый head — последний элемент
        }
};

int main()
{
    SinglyLinkedList list;

    list.insertAtTail(1);
    list.insertAtTail(2);
    list.insertAtTail(3);
    list.insertAtTail(4);

    cout << "Original: ";
    list.display();

    list.reverseIterative();
    cout << "Iterative reversed: ";
    list.display();

    list.reverseRecursive();
    cout << "Recursive reversed: ";
    list.display();

    list.reverseUsingStack();
    cout << "Stack reversed: ";
    list.display();

    return 0;
}
