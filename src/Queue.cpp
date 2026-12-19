
#include "../include/Queue.h"
#include <iostream>

using namespace std;

// Constructor
Queue::Queue()
{
    front = nullptr;
    rear = nullptr;
    count = 0;
}

// Destructor
Queue::~Queue()
{
    clear();
}

// Add a request to the rear of the queue
bool Queue::enqueue(const SimulationRecord &record)
{

    QueueNode *newNode = new QueueNode(record);

    // If queue is empty, front and rear point to new node
    if (isEmpty())
    {
        front = newNode;
        rear = newNode;
    }
    else
    {
        rear->next = newNode;
        rear = newNode;
    }

    count++;

    cout << "\nSimulation request added to queue successfully.\n";

    return true;
}

// Remove the request from the front of the queue
bool Queue::dequeue(SimulationRecord &removedRecord)
{

    if (isEmpty())
    {
        cout << "\nQueue is empty. No pending requests.\n";
        return false;
    }

    QueueNode *temp = front;

    removedRecord = front->data;

    front = front->next;

    // If queue becomes empty, rear must also become nullptr
    if (front == nullptr)
    {
        rear = nullptr;
    }

    delete temp;

    count--;

    cout << "\nNext simulation request removed from queue.\n";

    return true;
}

// Display all pending requests
void Queue::display() const
{

    if (isEmpty())
    {
        cout << "\nNo pending simulation requests.\n";
        return;
    }

    QueueNode *current = front;

    cout << "\n===== PENDING SIMULATION REQUESTS =====\n";

    while (current != nullptr)
    {

        cout << "\nRequest ID: " << current->data.id;
        cout << "\nScenario: " << current->data.scenarioName;
        cout << "\nAffected Sector: " << current->data.affectedSector;
        cout << "\nInitial Shock: "
             << current->data.initialShock << "%";

        cout << "\nAffected Sectors: "
             << current->data.affectedSectors;

        cout << "\n--------------------------------------\n";

        current = current->next;
    }
}

// Check whether queue is empty
bool Queue::isEmpty() const
{
    return front == nullptr;
}

// Return number of pending requests
int Queue::getCount() const
{
    return count;
}

// Remove all pending requests
void Queue::clear()
{

    while (front != nullptr)
    {

        QueueNode *temp = front;

        front = front->next;

        delete temp;
    }

    rear = nullptr;
    count = 0;
}
