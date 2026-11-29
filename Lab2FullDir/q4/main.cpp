#include <iostream>
using namespace std;

// Lab 4 — Linked List Queue
// Implement the same operations using Nodes.
//
// Requirements:
// Maintain front and rear pointers.
// Enqueue at rear.
// Dequeue from front.
// Handle the empty Queue.
// Handle removing the final node.
// Implement clear and destructor.
// Define a safe copying policy.
//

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


int main() {
    Queue q;
    try {
        q.enqueue(1);
        q.Display();
        q.enqueue(2);
        q.Display();
        q.enqueue(3);
        q.Display();
        q.enqueue(4);
        q.Display();
        q.enqueue(5);
        q.Display();
        q.dequeue();
        q.Display();
        q.enqueue(6);
        q.Display();
        // q.enqueue(7);
        q.Display();
        q.dequeue();
        q.Display();
        q.dequeue();
        q.Display();
        q.dequeue();
        q.Display();
        q.dequeue();
        q.Display();
        q.dequeue();
        q.Display();
    }
    catch (const char* e) {
        cout << e << endl;
    }
}
