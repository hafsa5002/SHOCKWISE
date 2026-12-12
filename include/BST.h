
#ifndef BST_H
#define BST_H

#include "LinkedList.h"

struct BSTNode
{
    SimulationRecord data;
    BSTNode *left;
    BSTNode *right;

    BSTNode(const SimulationRecord &record)
        : data(record), left(nullptr), right(nullptr) {}
};

class BST
{
private:
    BSTNode *root;

    BSTNode *insertNode(BSTNode *node,
                        const SimulationRecord &record);

    BSTNode *searchNode(BSTNode *node, int id) const;

    BSTNode *deleteNode(BSTNode *node, int id);

    BSTNode *findMinimum(BSTNode *node) const;

    void displayInOrder(BSTNode *node) const;

    void clear(BSTNode *node);

public:
    BST();
    ~BST();

    BST(const BST &) = delete;
    BST &operator=(const BST &) = delete;

    bool insert(const SimulationRecord &record);

    bool search(int id, SimulationRecord &result) const;

    bool remove(int id);

    void display() const;

    bool isEmpty() const;
    void clear();
};

#endif
