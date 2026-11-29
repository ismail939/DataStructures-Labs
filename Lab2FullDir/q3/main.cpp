// Lab 3 — Circular Queue
// Implement:
//
// void enqueue(int value);
// void dequeue();
// int front();
// int back();
// bool empty();
// bool full();
// int size();
// Requirements:
// Use a fixed array.
// Start with capacity 5.
// Use modulo for wrap-around.
// Track the number of elements.
// Avoid shifting elements.

#include <iostream>
using namespace std;

class CircularQueue {
public:
    int arr[5];
    int front, rear;
    int capacity;
    int size;
    CircularQueue() {
        front=-1;
        rear=-1;
        capacity=5;
        size=0;
    }
    bool isFull() {
        return (rear+1)%capacity==front;
    }
    bool isEmpty() {
        return (front == -1 && rear == -1);
    }
    int frontValue() {
        if (isEmpty()) {
            throw "Queue is empty";
        }
        return arr[front];
    }
    int rearValue() {
        if (isEmpty()) {
            throw "Queue is empty";
        }
        return arr[rear];
    }
    void enqueue(int value) {
        if (isFull()) {
            throw "Queue is full";
        }
        if (isEmpty()) {
            front = 0;
        }
        rear = (rear+1)%capacity;
        arr[rear]=value;
        size++;
    }
    void dequeue() {
        if (isEmpty()) {
            throw "Queue is empty";
        }
        size--;
        if (size==0) {
            front=-1;
            rear=-1;
            return;
        }
        front=(front+1)%capacity;
    }
    int Size() {
        return size;
    }
    void Display() {
        if (isEmpty()) {
            cout<<"Queue is empty"<<endl;
        }
        else {
            int i = front;
            while (i!=rear) {
                cout<<arr[i]<<" ";
                i=(i+1)%capacity;
            }
            cout<< arr[rear]<<endl;
        }
        cout<<"size is "<<size<<endl;
    }
};

int main() {
    CircularQueue q;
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