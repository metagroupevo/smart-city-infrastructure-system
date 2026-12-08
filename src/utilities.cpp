#include "utilities.h"
#include "input.h"
#include "module_menu.h"
#include <iostream>

using namespace std;

const string UTILITY_STATUS[] = {"Normal", "Warning", "Outage"};

static int findUtility(const CityData& city, int id) {
    for (int i = 0; i < city.utilityCount; i++) {
        if (city.utilities[i].id == id) {
            return i;
        }
    }
    return -1;
}

static void printUtility(const Utility& utility) {
    cout << utility.id << " | " << utility.type << " | " << utility.area << " | "
         << utility.status << " | " << utility.usage << "%\n";
}

void utilityMenu(CityData& city) {
    while (true) {
        int choice = menu("UTILITY MONITORING (DYNAMIC ARRAY)", false);
        if (choice == 0) {
            return;
        }
        if (choice == 1) {
            if (city.utilityCount == city.utilityCapacity) {
                cout << "Dynamic array is full. Its allocated capacity remains fixed until "
                        "explicitly reallocated.\n";
                continue;
            }
            Utility utility;
            cout << "Utility ID: ";
            utility.id = readInt(1, 999999);
            if (findUtility(city, utility.id) >= 0) {
                cout << "Duplicate ID rejected.\n";
                continue;
            }
            cout << "Utility type: ";
            utility.type = readRequired();
            cout << "Area: ";
            utility.area = readRequired();
            cout << "Status (Normal/Warning/Outage): ";
            utility.status = readChoice(UTILITY_STATUS, 3);
            cout << "Usage (0-100): ";
            utility.usage = readDouble(0, 100);
            *(city.utilities + city.utilityCount) = utility;
            city.utilityCount++;
            cout << "Added using pointer arithmetic: *(utilities + index).\n";
        } else if (choice == 2) {
            if (city.utilityCount == 0) {
                cout << "No utility records.\n";
            } else {
                for (int i = 0; i < city.utilityCount; i++) {
                    Utility* utility = city.utilities + i;
                    cout << "Address " << utility << " -> ";
                    printUtility(*utility);
                }
            }
        } else {
            if (choice == 3) {
                cout << "ID to update: ";
            } else if (choice == 4) {
                cout << "ID to delete: ";
            } else {
                cout << "ID to search: ";
            }
            int id = readInt(1, 999999);
            int index = findUtility(city, id);
            if (index < 0) {
                cout << "Utility not found.\n";
                continue;
            }
            if (choice == 3) {
                Utility* utility = city.utilities + index;
                cout << "New type: ";
                utility->type = readRequired();
                cout << "New area: ";
                utility->area = readRequired();
                cout << "New status: ";
                utility->status = readChoice(UTILITY_STATUS, 3);
                cout << "New usage: ";
                utility->usage = readDouble(0, 100);
                cout << "Utility updated through pointer access.\n";
            } else if (choice == 4) {
                for (int j = index; j < city.utilityCount - 1; j++) {
                    *(city.utilities + j) = *(city.utilities + j + 1);
                }
                city.utilityCount--;
                cout << "Utility deleted.\n";
            } else {
                printUtility(*(city.utilities + index));
            }
        }
    }
}
