#include "../include/Household.h"
#include <iostream>
#include <iomanip>
#include <algorithm>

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