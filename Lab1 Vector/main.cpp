#include <iostream>
#include <stdexcept>
using namespace std;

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