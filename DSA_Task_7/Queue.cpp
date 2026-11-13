#include <iostream>
using namespace std;

class CircularQueue {
    int a[100];
    int frontIndex, rearIndex, count;
public:
    CircularQueue() { frontIndex = 0; rearIndex = -1; count = 0; }
    void enqueue(int x) {
        if (count == 100) { cout << "Queue full\n"; return; }
        rearIndex = (rearIndex + 1) % 100;
        a[rearIndex] = x;
        count++;
    }
    void dequeue() {
        if (count == 0) { cout << "Queue empty\n"; return; }
        frontIndex = (frontIndex + 1) % 100;
        count--;
    }
    int front() { return count == 0 ? -1 : a[frontIndex]; }
};

struct Node {
    int data;
    Node* prev;
    Node* next;
    Node(int x) { data = x; prev = NULL; next = NULL; }
};

class Deque {
    Node* first;
    Node* last;
public:
    Deque() { first = NULL; last = NULL; }
    ~Deque() { while (first != NULL) popFront(); }
    void pushFront(int x) {
        Node* p = new Node(x);
        p->next = first;
        if (first != NULL) first->prev = p;
        else last = p;
        first = p;
    }
    void pushBack(int x) {
        Node* p = new Node(x);
        p->prev = last;
        if (last != NULL) last->next = p;
        else first = p;
        last = p;
    }
    void popFront() {
        if (first == NULL) return;
        Node* p = first;
        first = first->next;
        if (first != NULL) first->prev = NULL;
        else last = NULL;
        delete p;
    }
    void popBack() {
        if (last == NULL) return;
        Node* p = last;
        last = last->prev;
        if (last != NULL) last->next = NULL;
        else first = NULL;
        delete p;
    }
    void display() {
        Node* p = first;
        while (p != NULL) {
            cout << p->data << " ";
            p = p->next;
        }
        cout << endl;
    }
};

// Simple singly linked list practice
struct ListNode {
    int data;
    ListNode* next;
    ListNode(int x) { data = x; next = NULL; }
};

void addEnd(ListNode*& head, int x) {
    ListNode* p = new ListNode(x);
    if (head == NULL) { head = p; return; }
    ListNode* temp = head;
    while (temp->next != NULL) temp = temp->next;
    temp->next = p;
}

void printList(ListNode* head) {
    while (head != NULL) {
        cout << head->data << " ";
        head = head->next;
    }
    cout << endl;
}

int main() {
    CircularQueue q;
    q.enqueue(10);
    q.enqueue(20);
    cout << "Queue front: " << q.front() << endl;
    q.dequeue();
    cout << "After dequeue: " << q.front() << endl;

    Deque d;
    d.pushBack(10);
    d.pushFront(5);
    d.pushBack(20);
    cout << "Deque: "; d.display();
    d.popFront();
    d.popBack();
    cout << "Deque after removing ends: "; d.display();

    ListNode* head = NULL;
    addEnd(head, 1);
    addEnd(head, 2);
    addEnd(head, 3);
    cout << "Linked list: "; printList(head);
    while (head != NULL) {
        ListNode* p = head;
        head = head->next;
        delete p;
    }
    return 0;
}
