
#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include <string>

struct SimulationRecord
{
    int id;
    std::string scenarioName;
    std::string affectedSector;
    double initialShock;
    int affectedSectors;
};

struct HistoryNode
{
    SimulationRecord data;
    HistoryNode *next;

    HistoryNode(const SimulationRecord &record)
        : data(record), next(nullptr) {}
};

class LinkedList
{
private:
    HistoryNode *head;
    int count;

public:
    LinkedList();
    ~LinkedList();

    LinkedList(const LinkedList &) = delete;
    LinkedList &operator=(const LinkedList &) = delete;

    void addRecord(const SimulationRecord &record);
    void displayHistory() const;
    void deleteRecord(int id);
    void clear();

    bool isEmpty() const;
    int getCount() const;
    bool saveToFile() const;
     bool loadFromFile();
     bool getRecordAt(int index, SimulationRecord& result) const;
};

#endif
