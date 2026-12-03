#include <iostream>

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
    void BubbleSort(){
        /// 2 1 5 4 3
        /// 1 2 5 4 3
        /// 1 2 5 4 3
        /// 1 2 4 5 3
        /// 1 2 4 3 5
        /// 1 2  4 3 5
        /// 1 2 4 3 5
        /// 1 2 3 4 5
        if(Size<=1) return;
        bool swapHappened=true;
        for(int i=0;(i<Size-1)&&swapHappened;i++){
        swapHappened = false;
        Node* cur = head;
        for(int j=0;(j<Size-1-i);j++){
                if(cur->data > cur->next->data){
                    int temp = cur->data;
                    cur->data = cur->next->data;
                    cur->next->data = temp;
                    swapHappened = true;
                }
                cur = cur->next;
        }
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



int main()
{
    LinkedList list1;
    list1.Add(2);
    list1.Add(1);
    list1.Add(5);
    list1.Add(4);
    list1.Add(3);
    list1.Display();
    list1.BubbleSort();
    list1.Display();
}
