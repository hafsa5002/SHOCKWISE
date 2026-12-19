#include "../include/Household.h"
#include <iostream>
#include <iomanip>
#include <algorithm>
#include <fstream>
#include <sstream>
using namespace std;

HouseholdManager::HouseholdManager() {
    count = 0;
}

// Calculate household vulnerability after the shock
void HouseholdManager::calculateVulnerability(Household& household) {

    household.newTotalExpenses =
        household.energyExpense +
        household.transportExpense +
        household.foodExpense;

    if (household.monthlyIncome > 0) {

        household.disposableIncome =
            household.monthlyIncome - household.newTotalExpenses;

        household.vulnerabilityScore =
            (household.newTotalExpenses / household.monthlyIncome) * 100;
    }
    else {
        household.disposableIncome = 0;
        household.vulnerabilityScore = 100;
    }
}

// Add a household to the array
bool HouseholdManager::addHousehold(const Household& household) {

    if (count >= MAX_HOUSEHOLDS) {
        cout << "\nHousehold array is full.\n";
        return false;
    }

    if (household.id <= 0 || household.monthlyIncome <= 0 ||
        household.energyExpense < 0 ||
        household.transportExpense < 0 ||
        household.foodExpense < 0) {

        cout << "\nInvalid household information.\n";
        return false;
    }

    for (int i = 0; i < count; i++) {

        if (households[i].id == household.id) {
            cout << "\nHousehold ID already exists.\n";
            return false;
        }
    }

    households[count] = household;

    calculateVulnerability(households[count]);

    count++;

    cout << "\nHousehold added successfully.\n";

    return true;
}

// Apply an energy-price shock to household expenses
void HouseholdManager::simulateImpact(double energyShockPercent) {

    if (isEmpty()) {
        cout << "\nNo household records available.\n";
        return;
    }

    if (energyShockPercent < 0) {
        cout << "\nShock percentage cannot be negative.\n";
        return;
    }

    for (int i = 0; i < count; i++) {

        // Direct effect on household energy expenses
        double newEnergy =
            households[i].energyExpense *
            (1 + energyShockPercent / 100.0);

        // Assumed indirect effect on transportation
        double newTransport =
            households[i].transportExpense *
            (1 + (energyShockPercent * 0.40) / 100.0);

        // Assumed indirect effect on food
        double newFood =
            households[i].foodExpense *
            (1 + (energyShockPercent * 0.20) / 100.0);

        households[i].newTotalExpenses =
            newEnergy + newTransport + newFood;

        households[i].disposableIncome =
            households[i].monthlyIncome -
            households[i].newTotalExpenses;

        households[i].vulnerabilityScore =
            (households[i].newTotalExpenses /
             households[i].monthlyIncome) * 100;
    }

    cout << "\nEconomic shock applied to all households.\n";
}

// Display household information
void HouseholdManager::displayHouseholds() const {

    if (isEmpty()) {
        cout << "\nNo household records available.\n";
        return;
    }

    cout << fixed << setprecision(2);

    cout << "\n========== HOUSEHOLD IMPACT REPORT ==========\n";

    for (int i = 0; i < count; i++) {

        cout << "\nHousehold ID: " << households[i].id;
        cout << "\nName: " << households[i].name;

        cout << "\nMonthly Income: Rs. "
             << households[i].monthlyIncome;

        cout << "\nNew Monthly Expenses: Rs. "
             << households[i].newTotalExpenses;

        cout << "\nDisposable Income: Rs. "
             << households[i].disposableIncome;

        cout << "\nVulnerability Score: "
             << households[i].vulnerabilityScore << "%";

        cout << "\n--------------------------------------------\n";
    }
}

// Sort households by vulnerability, highest first
void HouseholdManager::sortByVulnerability() {

    if (isEmpty()) {
        cout << "\nNo households available to sort.\n";
        return;
    }

    // Bubble sort in descending order
    for (int i = 0; i < count - 1; i++) {

        for (int j = 0; j < count - i - 1; j++) {

            if (households[j].vulnerabilityScore <
                households[j + 1].vulnerabilityScore) {

                swap(households[j], households[j + 1]);
            }
        }
    }

    cout << "\nHouseholds sorted from most vulnerable to least vulnerable.\n";
}

// Search for a household using its ID
bool HouseholdManager::searchHousehold(
    int id, Household& result) const {

    for (int i = 0; i < count; i++) {

        if (households[i].id == id) {
            result = households[i];
            return true;
        }
    }

    return false;
}

int HouseholdManager::getCount() const {
    return count;
}

bool HouseholdManager::isEmpty() const {
    return count == 0;
}
// Save all household records to a text file
bool HouseholdManager::saveToFile() const {

    ofstream file("data/households.txt");

    if (!file.is_open()) {
        cout << "\nUnable to open household file for writing.\n";
        cout << "Make sure the data folder exists.\n";
        return false;
    }

    for (int i = 0; i < count; i++) {

        file << households[i].id << "|"
             << households[i].name << "|"
             << households[i].monthlyIncome << "|"
             << households[i].energyExpense << "|"
             << households[i].transportExpense << "|"
             << households[i].foodExpense << "|"
             << households[i].newTotalExpenses << "|"
             << households[i].disposableIncome << "|"
             << households[i].vulnerabilityScore << "\n";
    }

    file.close();

    cout << "\nHousehold records saved successfully!\n";

    return true;
}


// Load household records from a text file
bool HouseholdManager::loadFromFile() {

    ifstream file("data/households.txt");

    if (!file.is_open()) {
        cout << "\nHousehold file not found.\n";
        cout << "Save household records first.\n";
        return false;
    }

    Household loadedHouseholds[MAX_HOUSEHOLDS];
    int loadedCount = 0;

    string line;

    while (getline(file, line)) {

        if (loadedCount >= MAX_HOUSEHOLDS) {
            cout << "\nMaximum household capacity reached.\n";
            break;
        }

        stringstream ss(line);

        string fields[9];
        bool validLine = true;

        for (int i = 0; i < 9; i++) {

            if (!getline(ss, fields[i], '|')) {
                validLine = false;
                break;
            }
        }

        if (!validLine) {
            cout << "\nSkipping an invalid record in the file.\n";
            continue;
        }

        try {

            Household h;

            h.id = stoi(fields[0]);
            h.name = fields[1];
            h.monthlyIncome = stod(fields[2]);
            h.energyExpense = stod(fields[3]);
            h.transportExpense = stod(fields[4]);
            h.foodExpense = stod(fields[5]);
            h.newTotalExpenses = stod(fields[6]);
            h.disposableIncome = stod(fields[7]);
            h.vulnerabilityScore = stod(fields[8]);

            if (h.id <= 0 || h.monthlyIncome <= 0 ||
                h.energyExpense < 0 || h.transportExpense < 0 ||
                h.foodExpense < 0) {
                cout << "\nSkipping an invalid household record.\n";
                continue;
            }

            bool duplicate = false;

            for (int i = 0; i < loadedCount; i++) {
                if (loadedHouseholds[i].id == h.id) {
                    duplicate = true;
                    break;
                }
            }

            if (duplicate) {
                cout << "\nSkipping duplicate household ID.\n";
                continue;
            }

            loadedHouseholds[loadedCount] = h;
            loadedCount++;
        }
        catch (...) {
            cout << "\nSkipping a record with invalid numeric data.\n";
        }
    }

    file.close();

    // Replace current records only after reading the file
    for (int i = 0; i < loadedCount; i++) {
        households[i] = loadedHouseholds[i];
    }

    count = loadedCount;

    cout << "\n" << count
         << " household records loaded successfully!\n";

    return true;
}