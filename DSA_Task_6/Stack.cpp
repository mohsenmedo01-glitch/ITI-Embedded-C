#include <iostream>
#include <string>
using namespace std;

class ArrayStack {
    int a[100];
    int topIndex;
public:
    ArrayStack() { topIndex = -1; }
    void push(int x) {
        if (topIndex == 99) { cout << "Stack full\n"; return; }
        a[++topIndex] = x;
    }
    void pop() {
        if (topIndex == -1) { cout << "Stack empty\n"; return; }
        topIndex--;
    }
    int top() { return topIndex == -1 ? -1 : a[topIndex]; }
    bool empty() { return topIndex == -1; }
};

struct Node {
    int data;
    Node* next;
    Node(int x) { data = x; next = NULL; }
};

class LinkedStack {
    Node* head;
public:
    LinkedStack() { head = NULL; }
    ~LinkedStack() { while (head != NULL) pop(); }
    void push(int x) {
        Node* p = new Node(x);
        p->next = head;
        head = p;
    }
    void pop() {
        if (head == NULL) { cout << "Stack empty\n"; return; }
        Node* p = head;
        head = head->next;
        delete p;
    }
    int top() { return head == NULL ? -1 : head->data; }
    bool empty() { return head == NULL; }
};

bool balanced(string s) {
    char st[1000];
    int t = -1;
    for (int i = 0; i < (int)s.size(); i++) {
        char c = s[i];
        if (c == '(' || c == '[' || c == '{') {
            st[++t] = c;
        } else if (c == ')' || c == ']' || c == '}') {
            if (t == -1) return false;
            char x = st[t--];
            if ((c == ')' && x != '(') ||
                (c == ']' && x != '[') ||
                (c == '}' && x != '{')) return false;
        }
    }
    return t == -1;
}

int main() {
    ArrayStack a;
    a.push(10);
    a.push(20);
    cout << "Array stack top: " << a.top() << endl;
    a.pop();
    cout << "After pop: " << a.top() << endl;

    LinkedStack b;
    b.push(5);
    b.push(15);
    cout << "Linked stack top: " << b.top() << endl;
    b.pop();
    cout << "After pop: " << b.top() << endl;

    string s;
    cout << "Enter brackets: ";
    cin >> s;
    if (balanced(s)) cout << "Balanced\n";
    else cout << "Not balanced\n";
    return 0;
}
