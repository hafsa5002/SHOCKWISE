#ifndef STACK_H
#define STACK_H

#include "LinkedList.h"

struct StackNode
{
    SimulationRecord data;
    StackNode *next;

    StackNode(const SimulationRecord &record)
        : data(record), next(nullptr) {}
};

class Stack
{
private:
    StackNode *top;
    int count;

public:
    Stack();
    ~Stack();

    Stack(const Stack &) = delete;
    Stack &operator=(const Stack &) = delete;

    void push(const SimulationRecord &record);
    bool pop(SimulationRecord &removedRecord);
    void display() const;

    bool isEmpty() const;
    int getCount() const;
    void clear();
};

#endif