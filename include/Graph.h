
#ifndef GRAPH_H
#define GRAPH_H

#include <iostream>
#include <string>
using namespace std;

const int MAX_SECTORS = 20;

// Each edge represents a dependency between two sectors.
struct Edge {
    int destination;
    double weight;
    Edge* next;

    Edge(int dest, double w) {
        destination = dest;
        weight = w;
        next = nullptr;
    }
};

// Each vertex represents an economic sector.
struct Vertex {
    int id;
    string name;
    Edge* head;

    Vertex() {
        id = -1;
        name = "";
        head = nullptr;
    }
};

class Graph {
private:
    Vertex vertices[MAX_SECTORS];
    int vertexCount;

    int findSectorIndex(int id);
    void DFSUtil(int index, bool visited[]);

public:
    Graph();
    ~Graph();

    bool addSector(int id, string name);
    bool addDependency(int sourceID, int destinationID,
                       double coefficient);

    void displayGraph();
    void BFS(int startID);
    void DFS(int startID);

    void propagateShock(int startID, double magnitude);
    void getShockImpacts(
    int startID,
    double magnitude,
    string sectorNames[],
    double impactValues[],
    int& resultCount
);
};

#endif
