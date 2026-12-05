#include <iostream>
#include <queue>
#include <stack>
#include <algorithm>
#include <utility>
using namespace std;

//
///Lab 4 Tree
///1. Write a function that takes the root of a binary tree and returns its Maximum Depth / Height, measured by the number of nodes along the longest path.
///            1.a.  Approach 1 (Recursive - DFS): Using recursion to explore subtrees.
///            1.b. Approach 2 (Iterative - BFS): Using a Queue to traverse the tree level by level without recursion.
class Node{
    public:
    int data;
    Node* left;
    Node* right;
    Node(){
        left = nullptr;
        right = nullptr;
    }
    Node(int data, Node* left=nullptr, Node* right=nullptr){
        this->data = data;
        this->left = left;
        this->right = right;
    }
};

class BinarySearchTree{
    Node* root;
    public:
    BinarySearchTree(){
        root = nullptr;
    }
    void Add(int data){
        Node* newNode = new Node(data);
        bool isLeft = true;
        if(root == nullptr){ // then the new node is the root
            root = newNode;
        }else{
            Node* cur=root, *parent=nullptr;

            while(cur!=nullptr){
                parent = cur;
                if(newNode->data>=cur->data){ // more or equal
                    cur=cur->right;
                    isLeft = false;
                }else{ // less
                    cur=cur->left;
                    isLeft = true;
                }
            }
            // insert the data
            if(isLeft){
                parent->left = newNode;
            }
            else{
                parent->right = newNode;
            }
        }
    }
    void Print(){
        if(root==nullptr) return;
        // breadth first level by level
        queue<Node*> qTraversal;
        qTraversal.push(root);
        while(!qTraversal.empty()){
            cout<< qTraversal.front()->data<<" ";
            Node* frontt = qTraversal.front();
            if(frontt->left) qTraversal.push(frontt->left);
            if(frontt->right) qTraversal.push(frontt->right);
            qTraversal.pop();
           }
        }
        void PrintStackDFS(){
            if(root==nullptr) return;
            stack<Node*>s;
            s.push(root);
            while(!s.empty()){
                Node* top = s.top();
                cout<< top->data << " ";
                s.pop();
                if(top->right) s.push(top->right);
                if(top->left) s.push(top->left);
            }
        }
    int GetMaxDepthDFSIterative(){
        if(root==nullptr) return 0;
        int maxDepth=0;
            stack<pair<Node*, int>>s;
            s.push({root, 1});
            while(!s.empty()){
                Node* top = s.top().first;
                int depth = s.top().second;
                maxDepth = max(maxDepth, depth);
                s.pop();
                if(top->right) s.push({top->right, depth+1});
                if(top->left) s.push({top->left, depth+1});
            }
            return maxDepth;
    }
    int GetMaxDepthDFSRecursive(Node* cur, int depth=0){
        // base case
        if(cur==nullptr) return depth;
        return max(GetMaxDepthDFSRecursive(cur->left, depth+1), GetMaxDepthDFSRecursive(cur->right, depth+1));
    }
    int GetMaxDepthUser(){
        return GetMaxDepthDFSRecursive(this->root);
    }
    int GetMaxDepthBFSIterative(){
        int counter=0;
        if(root==nullptr) return 0;
        // breadth first level by level
        queue<Node*> qTraversal;
        qTraversal.push(root);
        while(!qTraversal.empty()){
            int Size = qTraversal.size();
            for(int i=0;i<Size;i++){
                Node* frontt = qTraversal.front();
                qTraversal.pop();
                if(frontt->left) qTraversal.push(frontt->left);
                if(frontt->right) qTraversal.push(frontt->right);
            }
            counter++;
        }
        return counter;
    }
    void printDLR(Node* cur){
        if(cur==nullptr) return;
        cout<< cur->data <<" ";
        printDLR(cur->left);
        printDLR(cur->right);
    }
    void printLRD(Node* cur){
        if(cur==nullptr) return;
        printLRD(cur->left);
        printLRD(cur->right);
        cout<< cur->data <<" ";
    }
    void printLDR(Node* cur){
        if(cur==nullptr) return;
        printLDR(cur->left);
        cout<< cur->data <<" ";
        printLDR(cur->right);
    }

    void PrintTreeInAllOrdersUser(){
        cout<< "Printing tree pre order\n";
        printDLR(this->root);
        cout<<endl;
        cout<< "Printing tree post order\n";
        printLRD(this->root);
        cout<<endl;
        cout<< "Printing tree in order\n";
        printLDR(this->root);
    }
};

int main()
{
    BinarySearchTree T1;
    T1.Add(4);
    T1.Add(6);
    T1.Add(2);
    T1.Add(7);
    T1.Add(5);
    T1.Add(-1);
    T1.Add(3);
    T1.Print();
    cout<<"\n";
    cout<< "Depth of tree using BFS is : "<<T1.GetMaxDepthBFSIterative()<<endl;
    T1.PrintStackDFS();
    cout<< endl;
    cout<< "Depth of tree using DFS Iterative is : "<< T1.GetMaxDepthDFSIterative()<<endl;
    cout<< "Depth of tree using DFS recursive is : "<< T1.GetMaxDepthUser()<<endl;
    T1.PrintTreeInAllOrdersUser();

}
