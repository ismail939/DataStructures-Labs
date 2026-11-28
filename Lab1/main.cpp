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
template<typename T>
class Vector {
    T* data;
    int Size;
    int Capacity;
public:
    Vector() {
        this->Capacity = 2;
        data = new T[Capacity];
        Size = 0;
    }
    Vector(int Capacity) {
        if (Capacity == 0) {
            throw out_of_range("Can't create a vector");
        }
        this->Capacity = Capacity;
        data = new T[Capacity];
        Size = 0;
    }
    // copy constructor
    Vector(const Vector& vec) {
        this->Capacity = vec.Capacity;
        this->Size = vec.Size;
        data = new T[this->Capacity];

        for (int i = 0; i < Size; i++) {
            data[i] = vec.data[i];
        }
    }
    Vector& operator=(const Vector& vec) {
        if (this == &vec) {
            return *this;
        }

        T* newData = new T[vec.Capacity];

        for (int i = 0; i < vec.Size; i++) {
            newData[i] = vec.data[i];
        }

        delete[] data;

        data = newData;
        Capacity = vec.Capacity;
        Size = vec.Size;

        return *this;
    }
    int size() {
        return Size;
    }
    void DoubleCapacity() {
        Capacity = this->Capacity*2;
        T* newData = new T[Capacity];
        for (int i=0; i<this->Size; i++) {
            newData[i] = this->data[i];
        }
        delete[] this->data;
        data = newData;
    }
    void PushBack(T element) {
        if (Size == Capacity) {
            DoubleCapacity();
        }
        this->data[Size++] = element;
    }
    T PopBack() {
        if (Size == 0) {
            throw out_of_range("Can't pop from an empty vector");
        }
        return data[--Size];
    }
    void Clear() {
        Size = 0;
    }
    T& operator[](int index) {
        if (index<0 || index>=this->Size) {
            throw out_of_range("Index out of range");
        }
        return data[index];
    }
    ~Vector() {
        delete[] data;
    }

};

// ### Day1 - Dynamic Array:
// #### 1- Implement Your Own Vector Class in C++
// - Your implementation must satisfy the following requirements:
//   - Implement dynamic memory allocation using new and delete[].
//   - Implement automatic capacity doubling (2 → 4 → 8 → 16).
//   - Implement dynamic resizing by allocating new memory and copying existing elements.
//   - Overload operator[] to access and modify elements using indexing.
//   - Implement push_back() to add new elements and handle capacity expansion.
//   - Implement pop_back() to remove the last element.
//   - Implement clear() to remove all elements while keeping allocated capacity.
//   - **Bonus Challenge:** Test your MyVector implementation with both primitive data types (int, double) and user-defined classes such as Customer.

class Customer {
public:
    string name;
    int id;
    Customer() {
        name="";
        id=-1;
    }
    Customer(string name, int id) {
        this->name = name;
        this->id = id;
    }

    friend ostream& operator<<(ostream& out, const Customer& c) {
        out << "Customer: " << c.name << " | ID: " << c.id;
        return out;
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
    // Test 1: int vector, default constructor, PushBack and DoubleCapacity
    Vector<int> nums;

    nums.PushBack(10);
    nums.PushBack(20);
    nums.PushBack(30);  // Should trigger capacity doubling

    cout << "Integer vector:\n";
    for (int i = 0; i < 3; i++)
        cout << nums[i] << " ";
    cout << "\n";

    // Test 2: PopBack
    cout << "\nPopBack returned: " << nums.PopBack() << endl;
    cout << "Size after PopBack: " << nums.size() << endl;

    // Test 3: Modify elements using operator[]
    nums[0] = 100;
    cout << "\nAfter modifying index 0: " << nums[0] << endl;

    // Test 4: Clear
    nums.Clear();
    nums.PushBack(5);
    nums.PushBack(15);

    cout << "\nAfter Clear and PushBack: ";
    cout << nums[0] << " " << nums[1] << endl;

    // Test 5: Constructor with custom capacity
    Vector<double> decimals(3);

    decimals.PushBack(1.5);
    decimals.PushBack(2.5);
    decimals.PushBack(3.5);
    decimals.PushBack(4.5);  // Should trigger capacity doubling

    cout << "\nDouble vector:\n";
    for (int i = 0; i < 4; i++)
        cout << decimals[i] << " ";
    cout << endl;

    // Test 6: String vector
    Vector<string> names(2);

    names.PushBack("Ali");
    names.PushBack("Ahmed");
    names.PushBack("Ismail");  // Should trigger capacity doubling

    cout << "\nString vector:\n";
    for (int i = 0; i < 3; i++)
        cout << names[i] << " ";
    cout << endl;

    // Test 7: Customer vector (user-defined class)
    Vector<Customer> customers(2);

    customers.PushBack(Customer("Ali", 101));
    customers.PushBack(Customer("Ahmed", 102));
    customers.PushBack(Customer("Ismail", 103)); // Should trigger capacity doubling

    cout << "\nCustomer vector:\n";
    for (int i = 0; i < 3; i++)
        cout << customers[i] << endl;

    // Test 8: PopBack Customer
    cout << "\nPopBack customer:\n";
    cout << customers.PopBack() << endl;

    // Test 9: Clear Customer vector
    customers.Clear();
    customers.PushBack(Customer("Sara", 104));

    cout << "\nAfter Clear and adding a new customer:\n";
    cout << customers[0] << endl;

    // Test 10: Empty vector PopBack exception
    Vector<int> empty;

    try {
        empty.PopBack();
    }
    catch (const out_of_range& e) {
        cout << "\nException caught: " << e.what() << endl;
    }

    return 0;
}