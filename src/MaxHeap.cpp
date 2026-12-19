#include "../include/MaxHeap.h"
#include <iostream>
#include <utility>

using namespace std;

MaxHeap::MaxHeap() {
    size = 0;
}

// Move a newly inserted item upwards
void MaxHeap::heapifyUp(int index) {

    while (index > 0) {

        int parent = (index - 1) / 2;

        if (heap[index].impactScore <= heap[parent].impactScore) {
            break;
        }

        swap(heap[index], heap[parent]);

        index = parent;
    }
}

// Move an item downwards to restore Max Heap property
void MaxHeap::heapifyDown(int index) {

    while (true) {

        int left = 2 * index + 1;
        int right = 2 * index + 2;

        int largest = index;

        if (left < size &&
            heap[left].impactScore > heap[largest].impactScore) {
            largest = left;
        }

        if (right < size &&
            heap[right].impactScore > heap[largest].impactScore) {
            largest = right;
        }

        if (largest == index) {
            break;
        }

        swap(heap[index], heap[largest]);

        index = largest;
    }
}

// Insert a sector and its impact score
bool MaxHeap::insert(string sectorName, double impactScore) {

    if (size >= MAX_HEAP_SIZE) {
        cout << "\nMax Heap is full. Cannot insert more sectors.\n";
        return false;
    }

    if (impactScore < 0) {
        cout << "\nImpact score cannot be negative.\n";
        return false;
    }

    heap[size].sectorName = sectorName;
    heap[size].impactScore = impactScore;

    heapifyUp(size);

    size++;

    cout << "\nSector impact inserted successfully.\n";

    return true;
}

// Remove and return the highest-impact sector
bool MaxHeap::extractMax(ImpactItem& highestImpact) {

    if (isEmpty()) {
        cout << "\nMax Heap is empty.\n";
        return false;
    }

    highestImpact = heap[0];

    heap[0] = heap[size - 1];

    size--;

    if (size > 0) {
        heapifyDown(0);
    }

    cout << "\nHighest-impact sector extracted successfully.\n";

    return true;
}

// Display heap elements
void MaxHeap::display() const {

    if (isEmpty()) {
        cout << "\nNo sector impact data available.\n";
        return;
    }

    cout << "\n===== SECTOR IMPACT MAX HEAP =====\n";

    for (int i = 0; i < size; i++) {

        cout << "\nSector: " << heap[i].sectorName;
        cout << "\nImpact Score: " << heap[i].impactScore;

        cout << "\n-----------------------------\n";
    }

    cout << "\nNote: The highest score is always at the root.\n";
}

bool MaxHeap::isEmpty() const {
    return size == 0;
}

int MaxHeap::getSize() const {
    return size;
}