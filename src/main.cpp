
#include <iostream>
#include <limits>
#include <string>
#include "../include/Graph.h"
#include "../include/LinkedList.h"
#include "../include/BST.h"
#include "../include/Queue.h"
#include "../include/Stack.h"
#include "../include/MaxHeap.h"
#include "../include/Household.h"

using namespace std;

// Display application header
void displayHeader()
{
    cout << "\n";
    cout << "===============================================\n";
    cout << "                 SHOCKWISE\n";
    cout << "       ECONOMIC SHOCK SIMULATION SYSTEM\n";
    cout << "===============================================\n";
}

// Display main menu
void displayMenu()
{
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
    cout << "12. Display BST Records\n";
    cout << "13. Search Simulation Record (BST)\n";
    cout << "14. Add Simulation Request to Queue\n";
    cout << "15. Process Next Simulation Request\n";
    cout << "16. View Pending Simulation Requests\n";
    cout << "17. View Processed Requests (Stack)\n";
    cout << "18. Retrieve Most Recently Processed Request\n";
    cout << "19. View Stack Size\n";
    cout << "20. Add Sector Impact Score to Max Heap\n";
    cout << "21. View Sector Impact Rankings\n";
    cout << "22. Extract Highest Impact Sector\n";
    cout << "23. Add Household Record\n";
    cout << "24. Simulate Household Economic Impact\n";
    cout << "25. View Household Impact Report\n";
    cout << "26. Sort Households by Vulnerability\n";
    cout << "27. Search Household by ID\n";
    cout << "28. Save Household Records to File\n";
    cout << "29. Load Household Records from File\n";
    cout << "30. Save Simulation History to File\n";
    cout << "31. Load Simulation History from File\n";
    cout << "0. Exit\n";
    cout << "=======================================\n";
    cout << "Enter your choice: ";
}

// Clear invalid input
void clearInput()
{
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int main()
{

    Graph economicGraph;
    LinkedList simulationHistory;
    BST simulationIndex;
    Queue simulationQueue;
    Stack processedStack;
    MaxHeap sectorImpactHeap;
    HouseholdManager householdManager;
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

    do
    {

        displayMenu();

        if (!(cin >> choice))
        {
            cout << "Invalid input! Enter a number.\n";
            clearInput();
            choice = -1;
            continue;
        }

        switch (choice)
        {

        case 1:
            cout << "\nEconomic Sectors:\n";
            economicGraph.displayGraph();
            break;

        case 2:
        {
            int id;
            string name;

            cout << "Enter sector ID: ";

            if (!(cin >> id))
            {
                clearInput();
                cout << "Invalid ID!\n";
                break;
            }

            cout << "Enter sector name (one word): ";
            cin >> name;

            economicGraph.addSector(id, name);
            break;
        }

        case 3:
        {
            int source, destination;
            double coefficient;

            cout << "Enter source sector ID: ";

            if (!(cin >> source))
            {
                clearInput();
                cout << "Invalid ID!\n";
                break;
            }

            cout << "Enter destination sector ID: ";

            if (!(cin >> destination))
            {
                clearInput();
                cout << "Invalid ID!\n";
                break;
            }

            cout << "Enter dependency coefficient (0-1): ";

            if (!(cin >> coefficient))
            {
                clearInput();
                cout << "Invalid coefficient!\n";
                break;
            }

            economicGraph.addDependency(
                source, destination, coefficient);
            break;
        }

        case 4:
            economicGraph.displayGraph();
            break;

        case 5:
        {
            int id;

            cout << "Enter starting sector ID: ";

            if (!(cin >> id))
            {
                clearInput();
                cout << "Invalid ID!\n";
                break;
            }

            economicGraph.BFS(id);
            break;
        }

        case 6:
        {
            int id;

            cout << "Enter starting sector ID: ";

            if (!(cin >> id))
            {
                clearInput();
                cout << "Invalid ID!\n";
                break;
            }

            economicGraph.DFS(id);
            break;
        }

        case 7:
        {
            int id;
            double magnitude;

            cout << "\nEnter initial sector ID: ";

            if (!(cin >> id))
            {
                clearInput();
                cout << "Invalid ID!\n";
                break;
            }

            cout << "Enter shock magnitude (%): ";

            if (!(cin >> magnitude))
            {
                clearInput();
                cout << "Invalid magnitude!\n";
                break;
            }

            if (magnitude < 0)
            {
                cout << "\nShock magnitude cannot be negative!\n";
                break;
            }

            // STEP 1: Display graph shock propagation
            economicGraph.propagateShock(id, magnitude);

            // STEP 2: Get sector impact values
            string sectorNames[MAX_SECTORS];
            double impactValues[MAX_SECTORS];
            int resultCount = 0;

            economicGraph.getShockImpacts(
                id,
                magnitude,
                sectorNames,
                impactValues,
                resultCount);

            // STEP 3: Rank affected sectors using Max Heap
            MaxHeap impactHeap;

            for (int i = 0; i < resultCount; i++)
            {
                impactHeap.insert(sectorNames[i], impactValues[i]);
            }

            cout << "\n========== SECTOR IMPACT RANKING ==========\n";

            ImpactItem highestImpact;

            int rank = 1;

            while (impactHeap.extractMax(highestImpact))
            {

                cout << rank << ". "
                     << highestImpact.sectorName
                     << " - "
                     << highestImpact.impactScore
                     << "% impact\n";

                rank++;
            }

            // STEP 4: Calculate household impact for an energy shock
            if (id == 1)
            {

                cout << "\n========== HOUSEHOLD IMPACT ==========\n";

                householdManager.simulateImpact(magnitude);

                householdManager.displayHouseholds();
            }
            else
            {

                cout << "\nHousehold impact calculation is currently "
                     << "configured for Energy sector shocks (ID 1).\n";
            }

            break;
        }
        // Add a sample history record
        case 8:
        {
            SimulationRecord record;

            cout << "\n--- ADD TEST SIMULATION RECORD ---\n";

            cout << "Enter record ID: ";
            if (!(cin >> record.id))
            {
                clearInput();
                cout << "Invalid ID!\n";
                break;
            }

            cout << "Enter scenario name: ";
            getline(cin >> ws, record.scenarioName);

            cout << "Enter affected sector: ";
            getline(cin >> ws, record.affectedSector);

            cout << "Enter initial shock percentage: ";
            if (!(cin >> record.initialShock))
            {
                clearInput();
                cout << "Invalid shock value!\n";
                break;
            }

            cout << "Enter number of affected sectors: ";
            if (!(cin >> record.affectedSectors))
            {
                clearInput();
                cout << "Invalid number!\n";
                break;
            }

            if (record.id <= 0 ||
                record.initialShock < 0 ||
                record.affectedSectors < 0)
            {
                cout << "Values must be non-negative and ID must be positive.\n";
                break;
            }

            SimulationRecord existingRecord;

            if (simulationIndex.search(record.id, existingRecord))
            {
                cout << "\nRecord ID already exists. Use a different ID.\n";
                break;
            }

            simulationHistory.addRecord(record);
            simulationIndex.insert(record);
            break;
        }

        // Display all history records
        case 9:
            cout << "\nTotal records: "
                 << simulationHistory.getCount() << "\n";

            simulationHistory.displayHistory();
            break;

        // Delete one record
        case 10:
        {
            int id;

            cout << "Enter record ID to delete: ";

            if (!(cin >> id))
            {
                clearInput();
                cout << "Invalid ID!\n";
                break;
            }

            simulationHistory.deleteRecord(id);
            simulationIndex.remove(id);
            break;
        }

        // Clear all history
        case 11:
        {
            char confirm;

            cout << "Are you sure you want to delete ALL history? (Y/N): ";
            cin >> confirm;

            if (confirm == 'Y' || confirm == 'y')
            {
                simulationHistory.clear();
                cout << "All simulation history cleared.\n";
            }
            else
            {
                cout << "Operation cancelled.\n";
            }

            break;
        }

            // Display all BST records
        case 12:

            simulationIndex.display();

            break;

        // Search for a record using BST
        case 13:
        {

            int id;
            SimulationRecord result;

            cout << "\nEnter record ID to search: ";

            if (!(cin >> id))
            {
                clearInput();
                cout << "Invalid ID!\n";
                break;
            }

            if (simulationIndex.search(id, result))
            {

                cout << "\nRecord found!\n";

                cout << "\nRecord ID: " << result.id;
                cout << "\nScenario: " << result.scenarioName;
                cout << "\nAffected Sector: " << result.affectedSector;
                cout << "\nInitial Shock: " << result.initialShock << "%";
                cout << "\nAffected Sectors: " << result.affectedSectors;

                cout << "\n";
            }
            else
            {
                cout << "\nRecord not found.\n";
            }

            break;
        }
        case 14:
        {

            SimulationRecord request;

            cout << "\n--- ADD SIMULATION REQUEST ---\n";

            cout << "Enter request ID: ";
            if (!(cin >> request.id))
            {
                clearInput();
                cout << "Invalid ID!\n";
                break;
            }

            cout << "Enter scenario name: ";
            getline(cin >> ws, request.scenarioName);

            cout << "Enter affected sector: ";
            getline(cin >> ws, request.affectedSector);

            cout << "Enter initial shock percentage: ";
            if (!(cin >> request.initialShock))
            {
                clearInput();
                cout << "Invalid shock value!\n";
                break;
            }

            cout << "Enter number of affected sectors: ";
            if (!(cin >> request.affectedSectors))
            {
                clearInput();
                cout << "Invalid number!\n";
                break;
            }

            if (request.id <= 0 ||
                request.initialShock < 0 ||
                request.affectedSectors < 0)
            {

                cout << "Invalid values. Please enter non-negative values and a positive ID.\n";
                break;
            }

            simulationQueue.enqueue(request);

            break;
        }
        case 15:
        {

            SimulationRecord request;

            if (simulationQueue.dequeue(request))
            {

                cout << "\n===== PROCESSED REQUEST =====\n";

                cout << "Request ID: " << request.id << "\n";
                cout << "Scenario: " << request.scenarioName << "\n";
                cout << "Affected Sector: " << request.affectedSector << "\n";
                cout << "Initial Shock: " << request.initialShock << "%\n";

                cout << "Affected Sectors: "
                     << request.affectedSectors << "\n";

                processedStack.push(request);

                cout << "\nRequest has been removed from pending queue.\n";
            }

            break;
        }
        case 16:

            cout << "\nTotal pending requests: "
                 << simulationQueue.getCount() << "\n";

            simulationQueue.display();

            break;

        case 17:

            processedStack.display();

            break;

        case 18:
        {

            SimulationRecord request;

            if (processedStack.pop(request))
            {

                cout << "\n===== MOST RECENTLY PROCESSED REQUEST =====\n";

                cout << "Request ID: " << request.id << "\n";
                cout << "Scenario: " << request.scenarioName << "\n";
                cout << "Affected Sector: " << request.affectedSector << "\n";
                cout << "Initial Shock: " << request.initialShock << "%\n";
                cout << "Affected Sectors: " << request.affectedSectors << "\n";
            }

            break;
        }

        case 19:

            cout << "\nTotal processed requests in stack: "
                 << processedStack.getCount() << "\n";

            break;
        case 20:
        {

            string sectorName;
            double impactScore;

            cout << "\nEnter sector name: ";
            getline(cin >> ws, sectorName);

            cout << "Enter simulated impact score: ";

            if (!(cin >> impactScore))
            {
                cout << "\nInvalid impact score.\n";
                clearInput();
                break;
            }

            sectorImpactHeap.insert(sectorName, impactScore);

            break;
        }

        case 21:

            sectorImpactHeap.display();

            cout << "\nTotal sectors ranked: "
                 << sectorImpactHeap.getSize() << "\n";

            break;

        case 22:
        {

            ImpactItem highestImpact;

            if (sectorImpactHeap.extractMax(highestImpact))
            {

                cout << "\n===== HIGHEST IMPACT SECTOR =====\n";

                cout << "Sector: "
                     << highestImpact.sectorName << "\n";

                cout << "Impact Score: "
                     << highestImpact.impactScore << "\n";
            }

            break;
        }
        case 23:
        {

            Household household;

            cout << "\nEnter Household ID: ";
            if (!(cin >> household.id))
            {
                cout << "\nInvalid ID.\n";
                clearInput();
                break;
            }

            cout << "Enter Household Name: ";
            getline(cin >> ws, household.name);

            cout << "Enter Monthly Income (Rs.): ";
            if (!(cin >> household.monthlyIncome))
            {
                cout << "\nInvalid income.\n";
                clearInput();
                break;
            }

            cout << "Enter Monthly Energy Expenses (Rs.): ";
            if (!(cin >> household.energyExpense))
            {
                cout << "\nInvalid expense.\n";
                clearInput();
                break;
            }

            cout << "Enter Monthly Transportation Expenses (Rs.): ";
            if (!(cin >> household.transportExpense))
            {
                cout << "\nInvalid expense.\n";
                clearInput();
                break;
            }

            cout << "Enter Monthly Food Expenses (Rs.): ";
            if (!(cin >> household.foodExpense))
            {
                cout << "\nInvalid expense.\n";
                clearInput();
                break;
            }

            householdManager.addHousehold(household);

            break;
        }

        case 24:
        {

            double shock;

            cout << "\nEnter energy price increase percentage: ";

            if (!(cin >> shock))
            {
                cout << "\nInvalid shock percentage.\n";
                clearInput();
                break;
            }

            householdManager.simulateImpact(shock);

            break;
        }

        case 25:

            householdManager.displayHouseholds();

            break;

        case 26:

            householdManager.sortByVulnerability();

            householdManager.displayHouseholds();

            break;

        case 27:
        {

            int id;
            Household found;

            cout << "\nEnter Household ID to search: ";

            if (!(cin >> id))
            {
                cout << "\nInvalid ID.\n";
                clearInput();
                break;
            }

            if (householdManager.searchHousehold(id, found))
            {

                cout << "\n===== HOUSEHOLD FOUND =====\n";

                cout << "ID: " << found.id << "\n";
                cout << "Name: " << found.name << "\n";
                cout << "Monthly Income: Rs. " << found.monthlyIncome << "\n";
                cout << "New Monthly Expenses: Rs. " << found.newTotalExpenses << "\n";
                cout << "Disposable Income: Rs. " << found.disposableIncome << "\n";
                cout << "Vulnerability Score: "
                     << found.vulnerabilityScore << "%\n";
            }
            else
            {
                cout << "\nHousehold not found.\n";
            }

            break;
        }
        case 28:

            householdManager.saveToFile();

            break;

        case 29:

            householdManager.loadFromFile();

            break;
        case 30:

            simulationHistory.saveToFile();

            break;

        case 31:
        {

            if (simulationHistory.loadFromFile())
            {

                // Clear old BST records
                simulationIndex.clear();

                // Rebuild BST from loaded Linked List records
                for (int i = 0; i < simulationHistory.getCount(); i++)
                {

                    SimulationRecord record;

                    if (simulationHistory.getRecordAt(i, record))
                    {
                        simulationIndex.insert(record);
                    }
                }

                cout << "\nBST synchronised with simulation history.\n";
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
