#include "../include/Stack.h"
#include <iostream>

using namespace std;

Stack::Stack()
{
    top = nullptr;
    count = 0;
}

Stack::~Stack()
{
    clear();
}

// Add a processed request to the top of the stack
void Stack::push(const SimulationRecord &record)
{

    StackNode *newNode = new StackNode(record);

    newNode->next = top;
    top = newNode;

    count++;

    cout << "\nRequest added to processed-request stack.\n";
}

// Remove the most recently processed request
bool Stack::pop(SimulationRecord &removedRecord)
{

    if (isEmpty())
    {
        cout << "\nStack is empty. No processed requests available.\n";
        return false;
    }

    StackNode *temp = top;

    removedRecord = top->data;

    top = top->next;

    delete temp;
    count--;

    cout << "\nMost recently processed request retrieved.\n";

    return true;
}

// Display requests from newest to oldest
void Stack::display() const
{

    if (isEmpty())
    {
        cout << "\nNo processed requests in stack.\n";
        return;
    }

    StackNode *current = top;

    cout << "\n===== PROCESSED REQUEST STACK =====\n";

    while (current != nullptr)
    {

        cout << "\nRequest ID: " << current->data.id;
        cout << "\nScenario: " << current->data.scenarioName;
        cout << "\nAffected Sector: " << current->data.affectedSector;
        cout << "\nInitial Shock: "
             << current->data.initialShock << "%";
        cout << "\nAffected Sectors: "
             << current->data.affectedSectors;

        cout << "\n----------------------------------\n";

        current = current->next;
    }
}

bool Stack::isEmpty() const
{
    return top == nullptr;
}

int Stack::getCount() const
{
    return count;
}

void Stack::clear()
{

    while (top != nullptr)
    {

        StackNode *temp = top;
        top = top->next;

        delete temp;
    }

    count = 0;
}