#include <iostream>
using namespace std;
// Lab 2 — Compute Factorial Using an Explicit Stack (No Recursion)
// Given a non-negative integer n, write a program to compute its factorial (n!) using an explicit stack data structure (without using recursion).
// ===========================================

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
    int Size;
    LinkedListStack() {
        Size=0;
        head = nullptr;
    }
    // copy constructor
    LinkedListStack(const LinkedListStack& stack) {
        Size=stack.Size;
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
            Size=stack.Size;
            head = nullptr;
            return *this;
        }
        Size=stack.Size;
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
        Size++;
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
        Size--;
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
        Size=0;
    }
    ~LinkedListStack() {
        clear();
    }
};

int Factorial(int n) {
    LinkedListStack stack;
    while (n>=1) {
        stack.push(n);
        n--;
    }
    int value;
    int result;
    while (stack.Size>1) {
        stack.pop(&value);
        result = value;
        stack.pop(&value);
        stack.push(value*result);
    }
    stack.pop(&value);
    return value;
}

int main() {
    cout<< Factorial(6);
}