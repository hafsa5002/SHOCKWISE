
#include "../include/LinkedList.h"
#include <iostream>

using namespace std;

LinkedList::LinkedList()
{
    head = nullptr;
    count = 0;
}

LinkedList::~LinkedList()
{
    clear();
}

void LinkedList::addRecord(const SimulationRecord &record)
{

    HistoryNode *newNode = new HistoryNode(record);

    newNode->next = head;
    head = newNode;

    count++;

    cout << "\nRecord saved successfully!\n";
}

void LinkedList::displayHistory() const
{

    if (isEmpty())
    {
        cout << "\nNo simulation history available.\n";
        return;
    }

    HistoryNode *current = head;

    cout << "\n===== SIMULATION HISTORY =====\n";

    while (current != nullptr)
    {

        cout << "\nRecord ID: " << current->data.id;
        cout << "\nScenario: " << current->data.scenarioName;
        cout << "\nAffected Sector: " << current->data.affectedSector;
        cout << "\nInitial Shock: " << current->data.initialShock << "%";
        cout << "\nAffected Sectors: " << current->data.affectedSectors;

        cout << "\n-----------------------------\n";

        current = current->next;
    }
}

void LinkedList::deleteRecord(int id)
{

    if (head == nullptr)
    {
        cout << "\nHistory is empty.\n";
        return;
    }

    if (head->data.id == id)
    {

        HistoryNode *temp = head;
        head = head->next;

        delete temp;
        count--;

        cout << "\nRecord deleted successfully.\n";
        return;
    }

    HistoryNode *current = head;

    while (current->next != nullptr &&
           current->next->data.id != id)
    {

        current = current->next;
    }

    if (current->next == nullptr)
    {
        cout << "\nRecord not found.\n";
        return;
    }

    HistoryNode *temp = current->next;
    current->next = temp->next;

    delete temp;
    count--;

    cout << "\nRecord deleted successfully.\n";
}

void LinkedList::clear()
{

    while (head != nullptr)
    {

        HistoryNode *temp = head;
        head = head->next;

        delete temp;
    }

    count = 0;
}

bool LinkedList::isEmpty() const
{
    return head == nullptr;
}

int LinkedList::getCount() const
{
    return count;
}
