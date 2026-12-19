#ifndef MAXHEAP_H
#define MAXHEAP_H

#include <string>

const int MAX_HEAP_SIZE = 50;

struct ImpactItem
{
    std::string sectorName;
    double impactScore;
};

class MaxHeap
{
private:
    ImpactItem heap[MAX_HEAP_SIZE];
    int size;

    void heapifyUp(int index);
    void heapifyDown(int index);

public:
    MaxHeap();

    bool insert(std::string sectorName, double impactScore);
    bool extractMax(ImpactItem &highestImpact);

    void display() const;

    bool isEmpty() const;
    int getSize() const;
};

#endif