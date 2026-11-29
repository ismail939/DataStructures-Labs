
// Lab 5 — Bonus
// Implement a Queue using two Stacks.
// Implement a Stack using two Queues.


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


class Node {
public:
    Node* next;
    int data;
    Node(int data) {
        next = nullptr;
        this->data = data;
    }
};

class Queue {
public:
    Node* front;
    Node* rear;
    int size;
    Queue() {
        front = nullptr;
        rear = nullptr;
        size=0;
    }
    // copy constructor
    Queue(const Queue& q) {
        if (q.front == nullptr) {
            front = nullptr;
            rear = nullptr;
            size=0;
            return;
        }
        this->front = new Node(q.front->data);
        Node* cur = q.front->next; // we take value from it and we make it move
        Node* temp = this->front;
        rear = temp;
        size = 1;
        while (cur != nullptr) {
            temp->next = new Node(cur->data);
            cur = cur->next;
            rear = temp->next;
            temp = temp->next;
            size++;
        }
    }
    Queue& operator=(const Queue& q) {
        if (this == &q)
            return *this;
        clear();
        if (q.front == nullptr) {
            front = nullptr;
            rear = nullptr;
            size=0;
            return *this;
        }

        this->front = new Node(q.front->data);
        rear = this->front;
        Node* cur = q.front->next; // we take value from it and we make it move
        Node* temp = this->front;
        size = 1;
        while (cur != nullptr) {
            temp->next = new Node(cur->data);
            cur = cur->next;
            rear = temp->next;
            temp = temp->next;
            size++;
        }
        return *this;
    }

    bool isEmpty() {
        return (front == nullptr && rear == nullptr);
    }
    int frontValue() {
        if (isEmpty()) {
            throw "Queue is empty";
        }
        return front->data;
    }
    int rearValue() {
        if (isEmpty()) {
            throw "Queue is empty";
        }
        return rear->data;
    }
    void enqueue(int value) {
        Node* newNode=new Node(value);
        size++;
        if (isEmpty()) {
            front = rear = newNode;
            return;
        }
        rear->next = newNode;
        rear = newNode;
    }
    void dequeue() {
        if (isEmpty()) {
            throw "Queue is empty";
        }
        Node* temp = front;
        front = front->next;
        delete temp;
        size--;
        if (size == 0) {
            front = nullptr;
            rear = nullptr;
        }
    }
    int Size() {
        return size;
    }
    void Display() {
        if (isEmpty()) {
            cout<<"Queue is empty"<<endl;
        }
        else {
            Node* cur = front;
            while (cur != nullptr) {
                cout<<cur->data<<" ";
                cur = cur->next;
            }
            cout<<endl;
        }
        cout<<"size is "<<size<<endl;
    }
    void clear() {
        Node* cur = front;
        Node* temp;
        while (cur != nullptr) {
            temp = cur;
            cur = cur->next;
            delete temp;
        }
    }
    ~Queue() {
        clear();
    }
};

class StackUsingTwoQueue {
    
};

class QueueUsingTwoStacks {

};

int main() {

}