#include <iostream>
using namespace std;

class NodeStack {
public:
    NodeStack* next;
    int data;
    NodeStack(int data) {
        next = nullptr;
        this->data = data;
    }
};
class LinkedListStack {
    NodeStack* head;
public:
    LinkedListStack() {
        head = nullptr;
    }
    // copy constructor
    LinkedListStack(const LinkedListStack& stack) {
        if (stack.head == nullptr) {
            head = nullptr;
            return;
        }
        this->head = new NodeStack(stack.head->data);
        NodeStack* cur = stack.head->next; // we take value from it and we make it move
        NodeStack* temp = this->head;
        while (cur != nullptr) {
            temp->next = new NodeStack(cur->data);
            cur = cur->next;
            temp = temp->next;
        }
    }
    LinkedListStack& operator=(const LinkedListStack& stack) {
        if (stack.head == nullptr) {
            head = nullptr;
            return *this;
        }
        this->head = new NodeStack(stack.head->data);
        NodeStack* cur = stack.head->next; // we take value from it and we make it move
        NodeStack* temp = this->head;
        while (cur != nullptr) {
            temp->next = new NodeStack(cur->data);
            cur = cur->next;
            temp = temp->next;
        }
        return *this;
    }
    void push(int data) {
        NodeStack* newNode = new NodeStack(data);
        newNode->next = head;
        head = newNode;
    }
    int pop(int* data) {
        if (head == nullptr) {
            cout<<"Stack is empty"<<endl;
            return -1;
        }
        NodeStack* temp = head;
        head = head->next;
        *data = temp->data;
        delete temp;
        return 0;
    }
    void clear() {
        NodeStack* temp = head;
        NodeStack* temptemp;
        while (temp != nullptr) {
            temptemp = temp;
            temp=temp->next;
            delete temptemp;
        }
        head = nullptr;
    }
    ~LinkedListStack() {
        clear();
    }
};

int main() {
    LinkedListStack s1;

    // Test push
    s1.push(10);
    s1.push(20);
    s1.push(30);

    // Test copy constructor
    LinkedListStack s2(s1);

    // Test pop on the copied stack
    int value;
    s2.pop(&value);
    cout << "Popped from s2: " << value << endl; // 30

    // Test that s1 is unaffected
    s1.pop(&value);
    cout << "Popped from s1: " << value << endl; // 30

    // Test assignment operator
    LinkedListStack s3;
    s3.push(100);
    s3.push(200);

    s3 = s1;

    s3.pop(&value);
    cout << "Popped from s3: " << value << endl; // 20

    // Test that s1 is unaffected by s3
    s1.pop(&value);
    cout << "Popped from s1: " << value << endl; // 20

    // Test clear
    s1.clear();

    // Test popping from an empty stack
    s1.pop(&value);

    // Test pushing after clear
    s1.push(50);
    s1.pop(&value);
    cout << "Popped after clear: " << value << endl; // 50

    // Test empty copy constructor
    LinkedListStack s4(s1);
    s1.clear();
    s4.pop(&value);
    cout << "Popped from s4: " << value << endl; // 50

    return 0;
}

