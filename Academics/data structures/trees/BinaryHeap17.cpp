// heap binary trees

// Parent(i)= [i/2]
// LeftChild(i)&=2i
// RightChild(i)&=2i+1


// #include <iostream>
// #include "TreePrinter.hpp"
// using namespace std;

// class MaxBinaryHeap
// {
// private:
//     int *arr;
//     int size;
//     int capacity;

//     bool isEmpty() { return (size == 0); }
//     bool isFull() { return (size == capacity); }
//     bool isValidIndex(int index) { return (index >= 0 && index < size); }

//     int getParentIndex(int index);
//     int getLeftChildIndex(int index);
//     int getRightChildIndex(int index);
//     int getLargerChildIndex(int leftChildIndex, int rightChildIndex);
//     void swapValues(int *val1, int *val2);
//     void heapifyUp(int index);
//     void heapifyDown(int index);

// public:
//     MaxBinaryHeap();
//     ~MaxBinaryHeap();
//     void insert(int value);
//     void removeMax();
//     int getMax();
//     int getSize();
//     void display() { TreePrinter<int>::print(arr, size); }
// };

// int main()
// {
//     MaxBinaryHeap priorityQueue;

//     priorityQueue.insert(10);
//     priorityQueue.insert(20);
//     priorityQueue.insert(30);
//     priorityQueue.display();

//     priorityQueue.removeMax();
//     priorityQueue.display();

//     cout << "Size: " << priorityQueue.getSize() << endl;
// }

// // Default constructor
// MaxBinaryHeap::MaxBinaryHeap()
// {
//     capacity = 10;
//     arr = new int[capacity];
//     size = 0;
// }

// // Destructor
// MaxBinaryHeap::~MaxBinaryHeap()
// {
//     delete[] arr;
// }

// // Insert an element at the end of the array and restore heap order
// void MaxBinaryHeap::insert(int value)
// {
//     if (isFull())
//     {
//         cout << "Heap is full." << endl;
//         return;
//     }

//     *(arr + size) = value;
//     size++;

//     heapifyUp(size - 1);
// }

// // Remove the root (maximum element) and restore heap order
// void MaxBinaryHeap::removeMax()
// {
//     if (isEmpty())
//     {
//         cout << "Heap is empty." << endl;
//         return;
//     }

//     swapValues(arr, arr + size - 1);

//     size--;

//     heapifyDown(0);
// }

// int MaxBinaryHeap::getParentIndex(int index)
// {
//     if (!isValidIndex(index) || index == 0)
//     {
//         return -1;
//     }

//     return (index - 1) / 2;
// }

// int MaxBinaryHeap::getLeftChildIndex(int index)
// {
//     int leftChildIndex = (2 * index) + 1;

//     if (!isValidIndex(index) || !isValidIndex(leftChildIndex))
//     {
//         return -1;
//     }

//     return leftChildIndex;
// }

// int MaxBinaryHeap::getRightChildIndex(int index)
// {
//     int rightChildIndex = (2 * index) + 2;

//     if (!isValidIndex(index) || !isValidIndex(rightChildIndex))
//     {
//         return -1;
//     }

//     return rightChildIndex;
// }

// int MaxBinaryHeap::getLargerChildIndex(int leftChildIndex, int rightChildIndex)
// {
//     // Only right child exists
//     if (!isValidIndex(leftChildIndex))
//     {
//         return rightChildIndex;
//     }

//     // Only left child exists
//     if (!isValidIndex(rightChildIndex))
//     {
//         return leftChildIndex;
//     }

//     int *leftChild = arr + leftChildIndex;
//     int *rightChild = arr + rightChildIndex;

//     return (*leftChild > *rightChild) ? leftChildIndex : rightChildIndex;
// }

// void MaxBinaryHeap::swapValues(int *val1, int *val2)
// {
//     int temp = *val1;
//     *val1 = *val2;
//     *val2 = temp;
// }

// void MaxBinaryHeap::heapifyUp(int index)
// {
//     int parentIndex = getParentIndex(index);

//     if (!isValidIndex(index) || !isValidIndex(parentIndex))
//     {
//         return;
//     }

//     int *parent = arr + parentIndex;
//     int *child = arr + index;

//     if (*child > *parent)
//     {
//         swapValues(child, parent);
//         heapifyUp(parentIndex);
//     }
// }

// void MaxBinaryHeap::heapifyDown(int index)
// {
//     int leftChildIndex = getLeftChildIndex(index);
//     int rightChildIndex = getRightChildIndex(index);

//     if (!isValidIndex(index) || (!isValidIndex(leftChildIndex) && !isValidIndex(rightChildIndex)))
//     {
//         return;
//     }

//     int *parent = arr + index;

//     int largerChildIndex = getLargerChildIndex(leftChildIndex, rightChildIndex);
//     int *largerChild = arr + largerChildIndex;

//     if (*parent < *largerChild)
//     {
//         swapValues(parent, largerChild);
//         heapifyDown(largerChildIndex);
//     }
// }

// // Return the maximum element at the root
// int MaxBinaryHeap::getMax()
// {
//     if (isEmpty())
//     {
//         cout << "Heap is empty." << endl;
//         return -1;
//     }

//     return *arr;
// }

// // Return the current number of elements
// int MaxBinaryHeap::getSize()
// {
//     return size;
// }






#include<iostream>

using namespace std;

class Heap
{
    private:
        int *h;
        int maxSize;    // capacity
        int n;          // no of elements
    public:
        Heap(int *arr, int ms, int sz)
        {
            h = arr; //point to the array 
            maxSize = ms; //maximum size
            n = sz; //number of elements in the array           
        }

        Heap(int ms)
        {
            maxSize = ms;
            h = new int[maxSize+1];
            n = 0;
        }
        void insert(int x);
        void print();
        int deleteMin();
        int deleteMinH();
        void heapify(int i);
        void buildHeap();
};

void Heap::insert(int x)
{
    if(n == maxSize)
    {
        cout<<"Heap is full"<<endl;
        return;
    }

    n++;
    int i;
    for (i = n; i > 1; i = i/2)
    {
        if (x >= h[i/2])
            break;

        h[i] = h[i/2]; 
        // h[i/2] = x;    
    }
    h[i] = x;
}

void Heap::print()
{
    for (int i = 1; i <= n; i++)
        cout<<h[i]<<"\t";
    cout<<endl;
}

// This is the wrong method to delete min
int Heap::deleteMin()
{
    if (n == 0) 
    {
        cout<<"Heap Empty..."<<endl;
        return 0;
    }
    
    int x = h[1];
    int last = h[n];
    n--;
    int i, j;
    for (i = 1, j = 2; j <= n; i = j, j *= 2) 
    {
        if (j < n)
            if (h[j] > h[j+1]) 
                j++;    // j points to the smaller child
        
        if (last <= h[j]) //final childs
            break;
        h[i] = h[j]; // move child up
    }
    h[i] = last;
    return x;
}

int Heap::deleteMinH()
{
    int root = h[1]; 
    h[1] = h[n]; //assign last element to first
    n--;
    heapify(1);
    return root;
}

void Heap::heapify(int i) 
{ 
    int smallest = i; // Initialize smallest as root 
    int l = 2 * i; // left = 2*i 
    int r = 2 * i + 1; // right = 2*i + 1
  
    // If left child is larger than root 
    if (l <= n && h[l] < h[smallest]) 
        smallest = l; 
  
    // If right child is smaller than smallest so far 
    if (r <= n && h[r] < h[smallest]) 
        smallest = r; 
  
    // If smallest is not parent 
    if (smallest != i) 
    { 
        swap(h[i], h[smallest]); 
  
        // Recursively heapify the affected sub-tree 
        heapify(smallest); 
    } 
} 
  
// Function to build a Min-Heap from the given array 
void Heap::buildHeap()
{ 
    // Index of last non-leaf node 
    int startIdx = (n / 2); 
  
    // Perform reverse level order traversal 
    // from last non-leaf node and heapify 
    // each node 
    for (int i = startIdx; i > 0; i--)
        heapify(i); 
}

int main()
{
    // Heap h(15);
    // h.insert(13);
    // h.insert(16);
    // h.insert(21);
    // h.insert(14);
    // h.insert(19);
    // h.print();
    // h.deleteMinH();
    // h.print();

    // Heap h1(15);
    // h1.insert(65);
    // h1.insert(26);
    // h1.insert(32);
    // h1.insert(24);
    // h1.insert(31);
    // h1.insert(19);
    // h1.insert(68);
    // h1.insert(21);
    // h1.insert(16);
    // h1.insert(13);
    // h1.insert(22);
    // //h1.insert(35);
    // h1.print();
    // h1.deleteMinH();
    // h1.print();

    cout<<"------------------------------"<<endl;
    int arr[] = {0, 65, 31, 32, 26, 21, 19, 68, 13, 24, 15, 14, 16, 5, 70, 12};
    int arr_sz = sizeof(arr)/sizeof(int);
    cout<<"Size of array: "<<arr_sz<<endl;
    Heap h2(arr, arr_sz, arr_sz-1);
    cout<<"Before heap: "<<endl;
    h2.print();
    h2.buildHeap();
    cout<<"After Heap: "<<endl;
    h2.print();
    return 0;
}

// another way to implement buildHeap function
// void MinBinaryHeap::buildHeap(int *values, int n)
// {
//     if (n > capacity)
//     {
//         delete[] arr;
//         capacity = n;
//         arr = new int[capacity];
//     }

//     for (int i = 0; i < n; i++)
//     {
//         *(arr + i) = *(values + i);
//     }
//     size = n;

//     for (int i = (size / 2) - 1; i >= 0; i--)
//     {
//         heapifyDown(i);
//     }
// }








// first we insert value in the array, and then this function is called for rearranging the values
// insertion time for one element is always O(log2(n))
// void Insert(int A[], int n)  // A[] represents the binary max heap , n represent the index at which the new element is stored

// Heap sort
// (1) createHeap of 'n' elements
// (2) then delete 'n' elements 1-by-1



// deleting an element and storing it at the last place
// int delete(int A[], int n)// deletion of one element takes log(n) time, so deletion of n elements takes nlog(n) time. so TC: O(nlog(n))

// inplace heap creation
// void createHeap()  // for one element log(n) time is taken so for n element n log(n) time is taken, so TC : O(nlog(n))


// in insertion, the direction of adjusting heap is from leaf towards to root
// and in deletion, the direction of adjusting is from root towards leaf
// both takes O(nlog(n)) time



// heapify
// heapify is faster method for creating a heap, here TC is O(n)



// binary heap as a priority queue
// heap helps us to implement priority queue
// heap is the best data structure for implementing priority queue
// both insertion and deletion takes log(n), log(n) time
// if we say smaller element is having higher priority then use min heap for priority queue

// larger the element higher the priority
// inertion takes O(1) time and deletion takes O(n) time




















// #include <iostream>
// #include <vector>
// #include <algorithm>
// using namespace std;

// class MinHeap
// {
// private:
//     // Index 0 is unused; actual heap starts at index 1.
//     vector<int> A = {0};

//     // Restore min-heap property by moving a node downward.
//     void SiftDown(int i, int n)
//     {
//         while (2 * i <= n)
//         {
//             int left = 2 * i;
//             int right = 2 * i + 1;
//             int smallest = left;

//             // Find the smaller child.
//             if (right <= n && A[right] < A[left])
//             {
//                 smallest = right;
//             }

//             // If parent is already smaller, heap property is satisfied.
//             if (A[i] <= A[smallest])
//             {
//                 break;
//             }

//             swap(A[i], A[smallest]);
//             i = smallest;
//         }
//     }

// public:
//     // Insert an element into the min-heap.
//     void Insert(int value)
//     {
//         A.push_back(value);

//         int i = static_cast<int>(A.size()) - 1;

//         // Sift up until the min-heap property is restored.
//         while (i > 1 && A[i] < A[i / 2])
//         {
//             swap(A[i], A[i / 2]);
//             i = i / 2;
//         }
//     }

//     // Get the minimum element without removing it.
//     bool GetMin(int &result) const
//     {
//         if (Empty())
//         {
//             return false;
//         }

//         result = A[1];
//         return true;
//     }

//     // Remove and return the minimum element.
//     bool DeleteMin(int &removed)
//     {
//         if (Empty())
//         {
//             return false;
//         }

//         removed = A[1];

//         // If only one element exists, remove it.
//         if (Size() == 1)
//         {
//             A.pop_back();
//             return true;
//         }

//         // Move the last element to the root.
//         A[1] = A.back();
//         A.pop_back();

//         // Restore min-heap property.
//         SiftDown(1, Size());

//         return true;
//     }

//     // Build a min-heap from an existing vector.
//     void BuildHeap(const vector<int> &values)
//     {
//         A.clear();
//         A.push_back(0);

//         for (int value : values)
//         {
//             A.push_back(value);
//         }

//         int n = Size();

//         // Start from the last internal node and sift down.
//         for (int i = n / 2; i >= 1; --i)
//         {
//             SiftDown(i, n);
//         }
//     }

//     // Display heap elements in array order.
//     void Display() const
//     {
//         if (Empty())
//         {
//             cout << "Heap is empty.\n";
//             return;
//         }

//         cout << "Min-Heap: ";

//         for (int i = 1; i <= Size(); ++i)
//         {
//             cout << A[i] << " ";
//         }

//         cout << '\n';
//     }

//     // Return the number of elements.
//     int Size() const
//     {
//         return static_cast<int>(A.size()) - 1;
//     }

//     // Check whether the heap is empty.
//     bool Empty() const
//     {
//         return Size() == 0;
//     }

//     // HeapSort: return elements in ascending order.
//     // The original heap remains unchanged.
//     vector<int> HeapSort() const
//     {
//         vector<int> result = A;

//         int n = static_cast<int>(result.size()) - 1;

//         // Local helper lambda to restore min-heap property.
//         auto siftDown = [&result](int i, int end)
//         {
//             while (2 * i <= end)
//             {
//                 int left = 2 * i;
//                 int right = 2 * i + 1;
//                 int smallest = left;

//                 if (right <= end &&
//                     result[right] < result[left])
//                 {
//                     smallest = right;
//                 }

//                 if (result[i] <= result[smallest])
//                 {
//                     break;
//                 }

//                 swap(result[i], result[smallest]);
//                 i = smallest;
//             }
//         };

//         // Move each minimum to the end of the active heap.
//         for (int end = n; end > 1; --end)
//         {
//             swap(result[1], result[end]);
//             siftDown(1, end - 1);
//         }

//         // A min-heap produces descending order with this
//         // swap-to-the-end approach, so reverse the result.
//         reverse(result.begin() + 1, result.end());

//         // Remove the unused index 0 before returning.
//         result.erase(result.begin());

//         return result;
//     }
// };

// int main()
// {
//     MinHeap heap;

//     heap.Insert(40);
//     heap.Insert(20);
//     heap.Insert(50);
//     heap.Insert(10);
//     heap.Insert(30);

//     heap.Display();

//     int result;

//     if (heap.GetMin(result))
//     {
//         cout << "Minimum element: " << result << '\n';
//     }

//     int removed;

//     if (heap.DeleteMin(removed))
//     {
//         cout << "Deleted minimum: " << removed << '\n';
//     }

//     heap.Display();

//     vector<int> values = {45, 12, 30, 8, 25, 60};

//     heap.BuildHeap(values);

//     cout << "\nAfter BuildHeap:\n";
//     heap.Display();

//     vector<int> sorted = heap.HeapSort();

//     cout << "Sorted elements: ";

//     for (int value : sorted)
//     {
//         cout << value << " ";
//     }

//     cout << '\n';

//     cout << "Heap size: " << heap.Size() << '\n';
//     cout << "Is heap empty? "
//          << (heap.Empty() ? "Yes" : "No") << '\n';

//     return 0;
// }













