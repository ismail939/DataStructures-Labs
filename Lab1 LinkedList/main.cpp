// Day1 - LinkedList:
/*
// // 1- insert node after given node
//     void InsertAfter(int data, int afterData);-----
// // 2- insert node before given node
// void InsertBefore(int data, int beforeData);
// // 3- get number of nodes
// int GetCount();
// // 4- get data in the given
// // 4.a- int GetDataByIndex(int index);
// //mylist.GetDataByIndex(0)
// //mylist.GetDataByIndex(1)
// //mylist.GetDataByIndex(2)
// // 4.b- Overloading Operator for []
// // mylist[0]
// // mylist[1]
*/

#include <iostream>
#include <stdexcept>
using namespace std;

class Node {
public:
    Node* prev;
    Node* next;
    int data;

    Node(const int data) {
        this->data = data;
        this->prev = nullptr;
        this->next = nullptr;
    }
};

class LinkedList {
    Node* head;
    Node* tail;
    int Size;

public:
    LinkedList() {
        head = tail = nullptr;
        Size = 0;
    }

    void InsertAfter(int data, int afterData) {
        Node* node = GetNodeUsingData(afterData);

        if (node != nullptr) {
            Node* newNode = new Node(data);
            Node* next = node->next;

            node->next = newNode;
            newNode->prev = node;
            newNode->next = next;

            if (next != nullptr)
                next->prev = newNode;
            else
                tail = newNode;

            Size++;
        }
        else {
            cout << "There is no node with such data\n";
        }
    }

    void InsertBefore(int data, int beforeData) {
        Node* node = GetNodeUsingData(beforeData);

        if (node != nullptr) {
            Node* newNode = new Node(data);

            if (node->prev != nullptr) {
                node->prev->next = newNode;
                newNode->prev = node->prev;
                newNode->next = node;
                node->prev = newNode;
            }
            else {
                newNode->next = node;
                node->prev = newNode;
                head = newNode;
            }

            Size++;
        }
        else {
            cout << "There is no node with such data\n";
        }
    }

    int GetCount() const {
        return Size;
    }

    int GetDataByIndex(int index) {
        if (index >= 0 && index < Size) {
            Node* cur = head;
            int i = 0;

            while (cur != nullptr) {
                if (index == i) {
                    return cur->data;
                }

                i++;
                cur = cur->next;
            }
        }
        else {
            throw out_of_range("Index out of range");
        }

        throw out_of_range("Index out of range");
    }

    int operator[](int index) {
        return GetDataByIndex(index);
    }

    void Add(int data) {
        Node* newNode = new Node(data);

        if (tail == nullptr) {
            tail = head = newNode;
        }
        else {
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }

        Size++;
    }

    void Display() {
        Node* cur = head;

        while (cur != nullptr) {
            cout << cur->data << " ";
            cur = cur->next;
        }

        cout << endl;
    }

    bool SearchNodeByData(int data) {
        Node* node = GetNodeUsingData(data);

        if (node != nullptr) {
            return true;
        }

        return false;
    }

    void RemoveNode(int data) {
        Node* node = GetNodeUsingData(data);

        if (node == nullptr) {
            cout << "There is no node with such data\n";
            return;
        }

        if (head == node) {
            head = head->next;

            if (head != nullptr)
                head->prev = nullptr;
            else
                tail = nullptr;
        }
        else if (tail == node) {
            tail = tail->prev;
            tail->next = nullptr;
        }
        else {
            Node* prev = node->prev;
            Node* next = node->next;

            prev->next = next;
            next->prev = prev;
        }

        delete node;
        Size--;
    }

    ~LinkedList() {
        Node* cur = head;
        Node* oldCur;

        while (cur != nullptr) {
            oldCur = cur;
            cur = cur->next;
            delete oldCur;
        }
    }

private:
    Node* GetNodeUsingData(int data) {
        Node* cur = head;

        while (cur != nullptr) {
            if (cur->data == data) {
                return cur;
            }

            cur = cur->next;
        }

        return nullptr;
    }
};

int main() {

    LinkedList mylist;

    // Test Add
    cout << "Adding nodes:\n";
    mylist.Add(10);
    mylist.Add(20);
    mylist.Add(30);
    mylist.Add(40);
    mylist.Display();  // 10 20 30 40

    // Test GetCount
    cout << "\nCount: " << mylist.GetCount() << endl;

    // Test InsertAfter
    cout << "\nInsert 25 after 20:\n";
    mylist.InsertAfter(25, 20);
    mylist.Display();  // 10 20 25 30 40

    // Test InsertBefore
    cout << "\nInsert 5 before 10:\n";
    mylist.InsertBefore(5, 10);
    mylist.Display();  // 5 10 20 25 30 40

    // Test GetDataByIndex
    cout << "\nGetDataByIndex:\n";
    cout << "Index 0: " << mylist.GetDataByIndex(0) << endl;
    cout << "Index 2: " << mylist.GetDataByIndex(2) << endl;
    cout << "Index 5: " << mylist.GetDataByIndex(5) << endl;

    // Test operator[]
    cout << "\nTesting operator[]:\n";
    cout << "mylist[0]: " << mylist[0] << endl;
    cout << "mylist[3]: " << mylist[3] << endl;

    // Test SearchNodeByData
    cout << "\nSearch:\n";
    cout << "Searching for 25: "
         << (mylist.SearchNodeByData(25) ? "Found" : "Not Found") << endl;

    cout << "Searching for 100: "
         << (mylist.SearchNodeByData(100) ? "Found" : "Not Found") << endl;

    // Test RemoveNode
    cout << "\nRemoving 25:\n";
    mylist.RemoveNode(25);
    mylist.Display();

    // Test removing head
    cout << "\nRemoving head (5):\n";
    mylist.RemoveNode(5);
    mylist.Display();

    // Test removing tail
    cout << "\nRemoving tail (40):\n";
    mylist.RemoveNode(40);
    mylist.Display();

    // Test Count after removal
    cout << "\nCount after removals: " << mylist.GetCount() << endl;

    // Test invalid index
    cout << "\nTesting invalid index:\n";
    try {
        cout << mylist[100] << endl;
    }
    catch (const out_of_range& e) {
        cout << e.what() << endl;
    }

    // Test removing nonexistent node
    cout << "\nRemoving nonexistent node (100):\n";
    mylist.RemoveNode(100);

    cout << "\nFinal list:\n";
    mylist.Display();

    return 0;
}