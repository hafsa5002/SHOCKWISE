#ifndef HOUSEHOLD_H
#define HOUSEHOLD_H

#include <string>

const int MAX_HOUSEHOLDS = 50;

struct Household {
    int id;
    std::string name;

    double monthlyIncome;

    double energyExpense;
    double transportExpense;
    double foodExpense;

    double newTotalExpenses;
    double disposableIncome;
    double vulnerabilityScore;
};

class HouseholdManager {
private:
    Household households[MAX_HOUSEHOLDS];
    int count;

    void calculateVulnerability(Household& household);

public:
    HouseholdManager();

    bool addHousehold(const Household& household);

    void simulateImpact(double energyShockPercent);

    void displayHouseholds() const;

    void sortByVulnerability();

    bool searchHousehold(int id, Household& result) const;

    int getCount() const;

    bool isEmpty() const;
    bool saveToFile() const;
bool loadFromFile();
};

#endif