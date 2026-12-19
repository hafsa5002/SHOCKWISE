
#ifndef QUEUE_H
#define QUEUE_H

#include "LinkedList.h"

struct QueueNode
{
    SimulationRecord data;
    QueueNode *next;

    QueueNode(const SimulationRecord &record)
        : data(record), next(nullptr) {}
};

class Queue
{
private:
    QueueNode *front;
    QueueNode *rear;
    int count;

public:
    Queue();
    ~Queue();

    Queue(const Queue &) = delete;
    Queue &operator=(const Queue &) = delete;

    bool enqueue(const SimulationRecord &record);
    bool dequeue(SimulationRecord &removedRecord);

    void display() const;
    bool isEmpty() const;
    int getCount() const;

    void clear();
};

#endif
