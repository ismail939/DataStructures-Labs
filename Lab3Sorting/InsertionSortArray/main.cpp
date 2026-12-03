#include <iostream>

using namespace std;

// insertion sort on array
// 2 1 5 4 3 we want to sort this array
// [2] | 1 5 4 3
// [1, 2] | 5 4 3
// [1, 2, 5] | 4 3
// [1, 2, 4, 5] | 3
// [1, 2, 3, 4, 5]
void insertionSort(int* arr, int Size){
    if(Size<=1) return;

    for(int i=1;i<Size;i++){
        // extract the element
        int element = arr[i];
        int j = i-1;
        while(j>=0&&element<arr[j]){
            arr[j+1]=arr[j];
            j--;
        }
        arr[j+1]=element;
    }
}
int main()
{
        int arr[]= {2, 1, 5, 4, 3, 600, 2, 4};
        insertionSort(arr, 8);
        for(auto num:arr){
            cout<< num << " ";
        }
}
