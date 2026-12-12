
#include <iostream>
#include <limits>
#include <string>
#include "../include/Graph.h"
#include "../include/LinkedList.h"

using namespace std;

// Display application header
void displayHeader() {
    cout << "\n";
    cout << "===============================================\n";
    cout << "                 SHOCKWISE\n";
    cout << "       ECONOMIC SHOCK SIMULATION SYSTEM\n";
    cout << "===============================================\n";
}

// Display main menu
void displayMenu() {
    cout << "\n============== MAIN MENU ==============\n";
    cout << "1. Display Economic Sectors\n";
    cout << "2. Add Economic Sector\n";
    cout << "3. Add Sector Dependency\n";
    cout << "4. Display Sector Network\n";
    cout << "5. BFS Traversal\n";
    cout << "6. DFS Traversal\n";
    cout << "7. Run Economic Shock Simulation\n";
    cout << "8. Add Test Simulation Record\n";
    cout << "9. View Simulation History\n";
    cout << "10. Delete Simulation Record\n";
    cout << "11. Clear All Simulation History\n";
    cout << "0. Exit\n";
    cout << "=======================================\n";
    cout << "Enter your choice: ";
}

// Clear invalid input
void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int main() {

    Graph economicGraph;
    LinkedList simulationHistory;

    // Predefined economic sectors
    economicGraph.addSector(1, "Energy");
    economicGraph.addSector(2, "Transportation");
    economicGraph.addSector(3, "Agriculture");
    economicGraph.addSector(4, "Manufacturing");
    economicGraph.addSector(5, "Food");
    economicGraph.addSector(6, "Healthcare");
    economicGraph.addSector(7, "Retail");
    economicGraph.addSector(8, "Construction");

    // Predefined economic dependencies
    economicGraph.addDependency(1, 2, 0.60);
    economicGraph.addDependency(2, 3, 0.40);
    economicGraph.addDependency(3, 5, 0.60);
    economicGraph.addDependency(1, 4, 0.30);
    economicGraph.addDependency(4, 7, 0.50);
    economicGraph.addDependency(2, 8, 0.30);

    int choice = -1;

    displayHeader();

    do {

        displayMenu();

        if (!(cin >> choice)) {
            cout << "Invalid input! Enter a number.\n";
            clearInput();
            choice = -1;
            continue;
        }

        switch (choice) {

            case 1:
                cout << "\nEconomic Sectors:\n";
                economicGraph.displayGraph();
                break;

            case 2: {
                int id;
                string name;

                cout << "Enter sector ID: ";

                if (!(cin >> id)) {
                    clearInput();
                    cout << "Invalid ID!\n";
                    break;
                }

                cout << "Enter sector name (one word): ";
                cin >> name;

                economicGraph.addSector(id, name);
                break;
            }

            case 3: {
                int source, destination;
                double coefficient;

                cout << "Enter source sector ID: ";

                if (!(cin >> source)) {
                    clearInput();
                    cout << "Invalid ID!\n";
                    break;
                }

                cout << "Enter destination sector ID: ";

                if (!(cin >> destination)) {
                    clearInput();
                    cout << "Invalid ID!\n";
                    break;
                }

                cout << "Enter dependency coefficient (0-1): ";

                if (!(cin >> coefficient)) {
                    clearInput();
                    cout << "Invalid coefficient!\n";
                    break;
                }

                economicGraph.addDependency(
                    source, destination, coefficient
                );
                break;
            }

            case 4:
                economicGraph.displayGraph();
                break;

            case 5: {
                int id;

                cout << "Enter starting sector ID: ";

                if (!(cin >> id)) {
                    clearInput();
                    cout << "Invalid ID!\n";
                    break;
                }

                economicGraph.BFS(id);
                break;
            }

            case 6: {
                int id;

                cout << "Enter starting sector ID: ";

                if (!(cin >> id)) {
                    clearInput();
                    cout << "Invalid ID!\n";
                    break;
                }

                economicGraph.DFS(id);
                break;
            }

            case 7: {
                int id;
                double magnitude;

                cout << "Enter initial sector ID: ";

                if (!(cin >> id)) {
                    clearInput();
                    cout << "Invalid ID!\n";
                    break;
                }

                cout << "Enter shock magnitude (%): ";

                if (!(cin >> magnitude)) {
                    clearInput();
                    cout << "Invalid magnitude!\n";
                    break;
                }

                economicGraph.propagateShock(id, magnitude);
                break;
            }

            // Add a sample history record
            case 8: {
                SimulationRecord record;

                cout << "\n--- ADD TEST SIMULATION RECORD ---\n";

                cout << "Enter record ID: ";
                if (!(cin >> record.id)) {
                    clearInput();
                    cout << "Invalid ID!\n";
                    break;
                }

                cout << "Enter scenario name: ";
                getline(cin >> ws, record.scenarioName);

                cout << "Enter affected sector: ";
                getline(cin >> ws, record.affectedSector);

                cout << "Enter initial shock percentage: ";
                if (!(cin >> record.initialShock)) {
                    clearInput();
                    cout << "Invalid shock value!\n";
                    break;
                }

                cout << "Enter number of affected sectors: ";
                if (!(cin >> record.affectedSectors)) {
                    clearInput();
                    cout << "Invalid number!\n";
                    break;
                }

                if (record.id <= 0 ||
                    record.initialShock < 0 ||
                    record.affectedSectors < 0) {
                    cout << "Values must be non-negative and ID must be positive.\n";
                    break;
                }

                simulationHistory.addRecord(record);
                break;
            }

            // Display all history records
            case 9:
                cout << "\nTotal records: "
                     << simulationHistory.getCount() << "\n";

                simulationHistory.displayHistory();
                break;

            // Delete one record
            case 10: {
                int id;

                cout << "Enter record ID to delete: ";

                if (!(cin >> id)) {
                    clearInput();
                    cout << "Invalid ID!\n";
                    break;
                }

                simulationHistory.deleteRecord(id);
                break;
            }

            // Clear all history
            case 11: {
                char confirm;

                cout << "Are you sure you want to delete ALL history? (Y/N): ";
                cin >> confirm;

                if (confirm == 'Y' || confirm == 'y') {
                    simulationHistory.clear();
                    cout << "All simulation history cleared.\n";
                }
                else {
                    cout << "Operation cancelled.\n";
                }

                break;
            }

            case 0:
                cout << "\nThank you for using ShockWise!\n";
                break;

            default:
                cout << "\nInvalid menu choice! Try again.\n";
        }

    } while (choice != 0);

    return 0;
}
