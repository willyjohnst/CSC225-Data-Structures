#include <iostream>

using namespace std;

class Minheap
{
private:
    int* harr;
    int capacity;
    int heap_size;
public:
    Minheap(int capacity);
    int parent(int i) { return ((i - 1) / 2); }
    int left(int i) { return (i * 2 + 1); }
    int right(int i) { return (i * 2 + 2); }
    
    int extractMin();
    void inorderPrint(int k);
    void decreaseKey(int i);
    void insertKey(int k);
    void deleteKey(int k);
    void Minheapify(int k);
    int getMin() { return harr[0]; }

};

static void swap(int* x, int* y) {
    int temp = *x;
    *x = *y;
    *y = temp;
}

void Minheap::insertKey(int k) {
    if (heap_size == capacity) {
        cout << "Error cannot insert more nodes. Heap is at capacity" << endl;
        return;
    }
    int i = heap_size;
    heap_size++;
    harr[i] = k;
    while (i != 0 && (harr[parent(i)] > harr[i])) {
        swap(&harr[i], &harr[parent(i)]);
        i = parent(i);
    }
}

Minheap::Minheap(int capacity) {
    heap_size = 0;
    this->capacity = capacity;
    harr = new int[capacity];
}

void Minheap::Minheapify(int i) {
    int smallest = i;
    int left = this->left(i);
    int right = this->right(i);

    if (harr[i] > harr[left] && left < heap_size) {
        smallest = left;
    }
    if (harr[smallest] > harr[right] && right < heap_size) {
        smallest = right;
    }

    if (smallest != i) {
        swap(&harr[i], &harr[smallest]);
        Minheapify(smallest);
    }
}

void Minheap::inorderPrint(int x) {
    if (x >= heap_size) {
        return;
    }
    inorderPrint(left(x));
    cout << harr[x] << "->";
    inorderPrint(right(x));
}

void Minheap::deleteKey(int key) {
    decreaseKey(key);
    extractMin();
}

void Minheap::decreaseKey(int i) {
    harr[i] = INT_MIN;
    while (i != 0 && (harr[parent(i)] > harr[i])) {
        swap(&harr[i], &harr[parent(i)]);
        i = parent(i);
    }
}

int Minheap::extractMin() {
    if (heap_size <= 0) return INT_MAX;
    if (heap_size == 1) {
        heap_size--;
        return harr[0];
    }

    // more than one element
    int root = harr[0]; // sets value to be returned as minimum
    harr[0] = harr[heap_size - 1]; // overwrites smallest w/ last element
    heap_size--; //removes last element (already replaced first element w/ it
    Minheapify(0); // reorders heap to keep Minheap format

    return root;
}

int main()
{
    Minheap min_heap = 6;
    min_heap.insertKey(1);
    min_heap.insertKey(3);
    min_heap.insertKey(6);
    min_heap.insertKey(5);
    min_heap.insertKey(9);
    min_heap.insertKey(8);
    min_heap.inorderPrint(0);
    cout << endl;
    min_heap.deleteKey(4);
    min_heap.inorderPrint(0);
}