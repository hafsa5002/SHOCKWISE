
#include "../include/Graph.h"

// Constructor
Graph::Graph() {
    vertexCount = 0;
}

// Destructor: release all dynamically allocated edges
Graph::~Graph() {
    for (int i = 0; i < vertexCount; i++) {
        Edge* current = vertices[i].head;

        while (current != nullptr) {
            Edge* temp = current;
            current = current->next;
            delete temp;
        }
    }
}

// Find a sector using its ID
int Graph::findSectorIndex(int id) {
    for (int i = 0; i < vertexCount; i++) {
        if (vertices[i].id == id) {
            return i;
        }
    }

    return -1;
}

// Add a new economic sector
bool Graph::addSector(int id, string name) {

    if (vertexCount >= MAX_SECTORS) {
        cout << "Maximum sector limit reached!\n";
        return false;
    }

    if (id <= 0 || name.empty()) {
        cout << "Invalid sector information!\n";
        return false;
    }

    if (findSectorIndex(id) != -1) {
        cout << "Sector ID already exists!\n";
        return false;
    }

    vertices[vertexCount].id = id;
    vertices[vertexCount].name = name;
    vertices[vertexCount].head = nullptr;

    vertexCount++;

    cout << "Sector added successfully!\n";
    return true;
}

// Add a directed dependency
bool Graph::addDependency(int sourceID,
                          int destinationID,
                          double coefficient) {

    int source = findSectorIndex(sourceID);
    int destination = findSectorIndex(destinationID);

    if (source == -1 || destination == -1) {
        cout << "Source or destination sector not found!\n";
        return false;
    }

    if (source == destination) {
        cout << "A sector cannot depend on itself!\n";
        return false;
    }

    if (coefficient < 0 || coefficient > 1) {
        cout << "Coefficient must be between 0 and 1!\n";
        return false;
    }

    // Prevent duplicate edges
    Edge* current = vertices[source].head;

    while (current != nullptr) {
        if (current->destination == destination) {
            cout << "Dependency already exists!\n";
            return false;
        }

        current = current->next;
    }

    // Insert new edge at the beginning of adjacency list
    Edge* newEdge = new Edge(destination, coefficient);

    newEdge->next = vertices[source].head;
    vertices[source].head = newEdge;

    cout << "Dependency added successfully!\n";
    return true;
}

// Display the entire sector network
void Graph::displayGraph() {

    cout << "\n========== ECONOMIC SECTOR NETWORK ==========\n";

    for (int i = 0; i < vertexCount; i++) {

        cout << vertices[i].id << " - "
             << vertices[i].name << " -> ";

        Edge* current = vertices[i].head;

        while (current != nullptr) {

            cout << vertices[current->destination].name
                 << " (" << current->weight << ")";

            if (current->next != nullptr) {
                cout << " -> ";
            }

            current = current->next;
        }

        cout << "\n";
    }
}

// Breadth First Search
void Graph::BFS(int startID) {

    int start = findSectorIndex(startID);

    if (start == -1) {
        cout << "Sector not found!\n";
        return;
    }

    bool visited[MAX_SECTORS] = {false};

    int queue[MAX_SECTORS];
    int front = 0;
    int rear = 0;

    visited[start] = true;
    queue[rear++] = start;

    cout << "\nBFS Traversal:\n";

    while (front < rear) {

        int currentIndex = queue[front++];

        cout << vertices[currentIndex].name << " -> ";

        Edge* current = vertices[currentIndex].head;

        while (current != nullptr) {

            int nextIndex = current->destination;

            if (!visited[nextIndex]) {

                visited[nextIndex] = true;
                queue[rear++] = nextIndex;
            }

            current = current->next;
        }
    }

    cout << "END\n";
}

// DFS recursive helper
void Graph::DFSUtil(int index, bool visited[]) {

    visited[index] = true;

    cout << vertices[index].name << " -> ";

    Edge* current = vertices[index].head;

    while (current != nullptr) {

        int nextIndex = current->destination;

        if (!visited[nextIndex]) {
            DFSUtil(nextIndex, visited);
        }

        current = current->next;
    }
}

// Depth First Search
void Graph::DFS(int startID) {

    int start = findSectorIndex(startID);

    if (start == -1) {
        cout << "Sector not found!\n";
        return;
    }

    bool visited[MAX_SECTORS] = {false};

    cout << "\nDFS Traversal:\n";

    DFSUtil(start, visited);

    cout << "END\n";
}

// Economic shock propagation using BFS
void Graph::propagateShock(int startID, double magnitude) {

    int start = findSectorIndex(startID);

    if (start == -1) {
        cout << "Initial sector not found!\n";
        return;
    }

    if (magnitude < 0) {
        cout << "Shock magnitude cannot be negative!\n";
        return;
    }

    bool visited[MAX_SECTORS] = {false};

    double impacts[MAX_SECTORS] = {0};

    int levels[MAX_SECTORS] = {0};

    int queue[MAX_SECTORS];
    int front = 0;
    int rear = 0;

    impacts[start] = magnitude;
    visited[start] = true;

    queue[rear++] = start;

    cout << "\n========== SHOCK PROPAGATION ==========\n";

    while (front < rear) {

        int currentIndex = queue[front++];

        cout << "\nLevel " << levels[currentIndex]
             << ": " << vertices[currentIndex].name
             << " | Impact: " << impacts[currentIndex]
             << "%\n";

        Edge* current = vertices[currentIndex].head;

        while (current != nullptr) {

            int nextIndex = current->destination;

            if (!visited[nextIndex]) {

                double nextImpact =
                    impacts[currentIndex] * current->weight;

                impacts[nextIndex] = nextImpact;

                levels[nextIndex] = levels[currentIndex] + 1;

                visited[nextIndex] = true;

                queue[rear++] = nextIndex;
            }

            current = current->next;
        }
    }

    cout << "\n========== FINAL IMPACT RESULTS ==========\n";

    for (int i = 0; i < vertexCount; i++) {

        if (visited[i]) {

            cout << vertices[i].name
                 << " : " << impacts[i]
                 << "%\n";
        }
    }
}
// Calculate sector impacts and return them to main.cpp
void Graph::getShockImpacts(
    int startID,
    double magnitude,
    string sectorNames[],
    double impactValues[],
    int& resultCount
) {

    resultCount = 0;

    int start = findSectorIndex(startID);

    if (start == -1 || magnitude < 0) {
        return;
    }

    bool visited[MAX_SECTORS] = {false};
    double impacts[MAX_SECTORS] = {0};

    int queue[MAX_SECTORS];
    int front = 0;
    int rear = 0;

    impacts[start] = magnitude;
    visited[start] = true;

    queue[rear++] = start;

    while (front < rear) {

        int currentIndex = queue[front++];

        Edge* current = vertices[currentIndex].head;

        while (current != nullptr) {

            int nextIndex = current->destination;

            if (!visited[nextIndex]) {

                double nextImpact =
                    impacts[currentIndex] * current->weight;

                impacts[nextIndex] = nextImpact;

                visited[nextIndex] = true;

                queue[rear++] = nextIndex;
            }

            current = current->next;
        }
    }

    // Copy affected sector names and impacts into output arrays
    for (int i = 0; i < vertexCount; i++) {

        if (visited[i]) {

            sectorNames[resultCount] = vertices[i].name;
            impactValues[resultCount] = impacts[i];

            resultCount++;
        }
    }
}