
#include "../include/LinkedList.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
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
// Save simulation history to a text file
bool LinkedList::saveToFile() const {

    ofstream file("data/simulation_history.txt");

    if (!file.is_open()) {
        cout << "\nUnable to open simulation history file.\n";
        cout << "Make sure the data folder exists.\n";
        return false;
    }

    HistoryNode* current = head;

    while (current != nullptr) {

        file << current->data.id << "|"
             << current->data.scenarioName << "|"
             << current->data.affectedSector << "|"
             << current->data.initialShock << "|"
             << current->data.affectedSectors << "\n";

        current = current->next;
    }

    file.close();

    cout << "\nSimulation history saved successfully!\n";

    return true;
}


// Load simulation history from a text file
bool LinkedList::loadFromFile() {

    ifstream file("data/simulation_history.txt");

    if (!file.is_open()) {
        cout << "\nSimulation history file not found.\n";
        return false;
    }

    vector<SimulationRecord> loadedRecords;
    string line;

    while (getline(file, line)) {

        stringstream ss(line);
        string fields[5];
        bool validLine = true;

        for (int i = 0; i < 5; i++) {
            if (!getline(ss, fields[i], '|')) {
                validLine = false;
                break;
            }
        }

        if (!validLine) {
            cout << "\nSkipping an invalid history record.\n";
            continue;
        }

        try {

            SimulationRecord record;

            record.id = stoi(fields[0]);
            record.scenarioName = fields[1];
            record.affectedSector = fields[2];
            record.initialShock = stod(fields[3]);
            record.affectedSectors = stoi(fields[4]);

            if (record.id <= 0 ||
                record.initialShock < 0 ||
                record.affectedSectors < 0) {

                cout << "\nSkipping an invalid history record.\n";
                continue;
            }

            bool duplicate = false;

            for (const SimulationRecord& existing : loadedRecords) {
                if (existing.id == record.id) {
                    duplicate = true;
                    break;
                }
            }

            if (duplicate) {
                cout << "\nSkipping duplicate simulation record ID.\n";
                continue;
            }

            loadedRecords.push_back(record);
        }
        catch (...) {
            cout << "\nSkipping a record with invalid numeric data.\n";
        }
    }

    file.close();

    // Replace current history with the loaded records
    clear();

    // Reverse insertion preserves the original newest-first order
    for (int i = static_cast<int>(loadedRecords.size()) - 1;
         i >= 0; i--) {

        addRecord(loadedRecords[i]);
    }

    cout << "\n" << loadedRecords.size()
         << " simulation records loaded successfully!\n";

    return true;
}
bool LinkedList::getRecordAt(
    int index, SimulationRecord& result) const {

    if (index < 0 || index >= count) {
        return false;
    }

    HistoryNode* current = head;

    for (int i = 0; i < index; i++) {
        current = current->next;
    }

    result = current->data;

    return true;
}