
#include "../include/BST.h"
#include <iostream>

using namespace std;

// Constructor
BST::BST()
{
    root = nullptr;
}

// Destructor
BST::~BST()
{
    clear(root);
}

// Insert a record into the BST
BSTNode *BST::insertNode(BSTNode *node,
                         const SimulationRecord &record)
{

    if (node == nullptr)
    {
        return new BSTNode(record);
    }

    if (record.id < node->data.id)
    {
        node->left = insertNode(node->left, record);
    }
    else if (record.id > node->data.id)
    {
        node->right = insertNode(node->right, record);
    }

    return node;
}

// Public insertion function
bool BST::insert(const SimulationRecord &record)
{

    SimulationRecord existingRecord;

    // Prevent duplicate IDs
    if (search(record.id, existingRecord))
    {
        cout << "\nRecord ID already exists in BST.\n";
        return false;
    }

    root = insertNode(root, record);

    cout << "\nRecord inserted into BST successfully.\n";
    return true;
}

// Search for a record recursively
BSTNode *BST::searchNode(BSTNode *node, int id) const
{

    if (node == nullptr || node->data.id == id)
    {
        return node;
    }

    if (id < node->data.id)
    {
        return searchNode(node->left, id);
    }

    return searchNode(node->right, id);
}

// Public search function

bool BST::search(int id, SimulationRecord &result) const
{

    BSTNode *found = searchNode(root, id);

    if (found == nullptr)
    {
        return false;
    }

    result = found->data;
    return true;
}

// Find the smallest node in a subtree
BSTNode *BST::findMinimum(BSTNode *node) const
{

    while (node != nullptr && node->left != nullptr)
    {
        node = node->left;
    }

    return node;
}

// Delete a node recursively
BSTNode *BST::deleteNode(BSTNode *node, int id)
{

    if (node == nullptr)
    {
        return nullptr;
    }

    if (id < node->data.id)
    {
        node->left = deleteNode(node->left, id);
    }
    else if (id > node->data.id)
    {
        node->right = deleteNode(node->right, id);
    }
    else
    {

        // Case 1: Node has no children
        if (node->left == nullptr &&
            node->right == nullptr)
        {

            delete node;
            return nullptr;
        }

        // Case 2: Node has only a right child
        else if (node->left == nullptr)
        {

            BSTNode *temp = node->right;

            delete node;

            return temp;
        }

        // Case 2: Node has only a left child
        else if (node->right == nullptr)
        {

            BSTNode *temp = node->left;

            delete node;

            return temp;
        }

        // Case 3: Node has two children
        else
        {

            // Find the in-order successor
            BSTNode *successor = findMinimum(node->right);

            // Copy successor's data
            node->data = successor->data;

            // Delete the original successor node
            node->right = deleteNode(
                node->right,
                successor->data.id);
        }
    }

    return node;
}

// Public deletion function
bool BST::remove(int id)
{

    if (searchNode(root, id) == nullptr)
    {
        cout << "\nRecord not found in BST.\n";
        return false;
    }

    root = deleteNode(root, id);

    cout << "\nRecord deleted successfully from BST.\n";

    return true;
}

// In-order traversal
void BST::displayInOrder(BSTNode *node) const
{

    if (node == nullptr)
    {
        return;
    }

    // Visit left subtree
    displayInOrder(node->left);

    // Display current node
    cout << "\nRecord ID: " << node->data.id;
    cout << "\nScenario: " << node->data.scenarioName;
    cout << "\nAffected Sector: " << node->data.affectedSector;
    cout << "\nInitial Shock: " << node->data.initialShock << "%";
    cout << "\nAffected Sectors: " << node->data.affectedSectors;

    cout << "\n-----------------------------\n";

    // Visit right subtree
    displayInOrder(node->right);
}

// Public display function
void BST::display() const
{

    if (isEmpty())
    {
        cout << "\nBST is empty.\n";
        return;
    }

    cout << "\n===== BST RECORDS (ASCENDING ID) =====\n";

    displayInOrder(root);
}

// Check whether BST is empty
bool BST::isEmpty() const
{
    return root == nullptr;
}

// Delete all nodes from memory
void BST::clear(BSTNode *node)
{

    if (node == nullptr)
    {
        return;
    }

    clear(node->left);
    clear(node->right);

    delete node;
}
// Public function to clear the entire BST
void BST::clear() {
    clear(root);
    root = nullptr;

    cout << "\nBST cleared successfully.\n";
}