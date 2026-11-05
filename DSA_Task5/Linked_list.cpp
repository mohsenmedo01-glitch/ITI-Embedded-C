#include <iostream>
using namespace std;

class Node
{
public:
    int data;
    Node* prev;
    Node* next;

    Node(int value)
    {
        data = value;
        prev = nullptr;
        next = nullptr;
    }
};

class DoublyLinkedList
{
private:
    Node* head;
    Node* tail;

public:

    // Constructor
    DoublyLinkedList()
    {
        head = nullptr;
        tail = nullptr;
    }

    // 1. Create DLL
    void createDLL(int n)
    {
        int value;

        for (int i = 0; i < n; i++)
        {
            cout << "Enter value: ";
            cin >> value;
            insertEnd(value);
        }
    }

    // 2. Display
    void display()
    {
        Node* temp = head;

        if (head == nullptr)
        {
            cout << "List is empty\n";
            return;
        }

        while (temp != nullptr)
        {
            cout << temp->data << " <-> ";
            temp = temp->next;
        }

        cout << "NULL\n";
    }

    // 3. Count
    int count()
    {
        int counter = 0;
        Node* temp = head;

        while (temp != nullptr)
        {
            counter++;
            temp = temp->next;
        }

        return counter;
    }

    // 4. Sum
    int sum()
    {
        int total = 0;
        Node* temp = head;

        while (temp != nullptr)
        {
            total += temp->data;
            temp = temp->next;
        }

        return total;
    }

    // 5. Maximum
    int maximum()
    {
        if (head == nullptr)
            return 0;

        int maxValue = head->data;
        Node* temp = head->next;

        while (temp != nullptr)
        {
            if (temp->data > maxValue)
                maxValue = temp->data;

            temp = temp->next;
        }

        return maxValue;
    }

    // 6. Minimum
    int minimum()
    {
        if (head == nullptr)
            return 0;

        int minValue = head->data;
        Node* temp = head->next;

        while (temp != nullptr)
        {
            if (temp->data < minValue)
                minValue = temp->data;

            temp = temp->next;
        }

        return minValue;
    }

    // 7. Insert at Head
    void insertHead(int value)
    {
        Node* newNode = new Node(value);

        if (head == nullptr)
        {
            head = tail = newNode;
            return;
        }

        newNode->next = head;
        head->prev = newNode;
        head = newNode;
    }

    // 8. Insert at End
    void insertEnd(int value)
    {
        Node* newNode = new Node(value);

        if (head == nullptr)
        {
            head = tail = newNode;
            return;
        }

        tail->next = newNode;
        newNode->prev = tail;
        tail = newNode;
    }

    // 9. Insert at Position (1-based)
    void insertPosition(int value, int position)
    {
        if (position < 1 || position > count() + 1)
        {
            cout << "Invalid Position\n";
            return;
        }

        if (position == 1)
        {
            insertHead(value);
            return;
        }

        if (position == count() + 1)
        {
            insertEnd(value);
            return;
        }

        Node* newNode = new Node(value);
        Node* temp = head;

        for (int i = 1; i < position - 1; i++)
        {
            temp = temp->next;
        }

        newNode->next = temp->next;
        newNode->prev = temp;

        temp->next->prev = newNode;
        temp->next = newNode;
    }

    // 10. Delete Head
    void deleteHead()
    {
        if (head == nullptr)
            return;

        Node* temp = head;

        if (head == tail)
        {
            head = tail = nullptr;
        }
        else
        {
            head = head->next;
            head->prev = nullptr;
        }

        delete temp;
    }

    // 11. Delete End
    void deleteEnd()
    {
        if (tail == nullptr)
            return;

        Node* temp = tail;

        if (head == tail)
        {
            head = tail = nullptr;
        }
        else
        {
            tail = tail->prev;
            tail->next = nullptr;
        }

        delete temp;
    }

    // 12. Delete at Position (1-based)
    void deletePosition(int position)
    {
        if (position < 1 || position > count())
        {
            cout << "Invalid Position\n";
            return;
        }

        if (position == 1)
        {
            deleteHead();
            return;
        }

        if (position == count())
        {
            deleteEnd();
            return;
        }

        Node* temp = head;

        for (int i = 1; i < position; i++)
        {
            temp = temp->next;
        }

        temp->prev->next = temp->next;
        temp->next->prev = temp->prev;

        delete temp;
    }

    // Destructor
    ~DoublyLinkedList()
    {
        Node* temp = head;

        while (temp != nullptr)
        {
            Node* nextNode = temp->next;
            delete temp;
            temp = nextNode;
        }

        head = tail = nullptr;
    }
};

int main()
{
    DoublyLinkedList DLL;

    DLL.createDLL(5);

    cout << "\nOriginal List:\n";
    DLL.display();

    cout << "\nCount: " << DLL.count() << endl;
    cout << "Sum: " << DLL.sum() << endl;
    cout << "Maximum: " << DLL.maximum() << endl;
    cout << "Minimum: " << DLL.minimum() << endl;

    DLL.insertHead(100);
    DLL.insertEnd(200);
    DLL.insertPosition(50, 3);

    cout << "\nAfter Insertion:\n";
    DLL.display();

    DLL.deleteHead();
    DLL.deleteEnd();
    DLL.deletePosition(2);

    cout << "\nAfter Deletion:\n";
    DLL.display();

    return 0;
}