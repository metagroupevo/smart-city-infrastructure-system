#include "modules.h"
#include "algorithms.h"
#include "roads.h"
#include "facilities.h"
#include "emergency.h"
#include "utilities.h"
#include "requests.h"
#include "input.h"
#include <iostream>

using namespace std;

int main() {
    cout << "Smart City Infrastructure System\n";
    cout << "Enter Utility Monitoring capacity (1-100): ";
    int capacity = readInt(1, MAX_RECORDS);
    CityData city;
    initializeCity(city, capacity);

    int choice;
    do {
        cout << "\n=== MAIN DASHBOARD ===\n";
        cout << "[1] Road & Transportation Management\n";
        cout << "[2] Public Facility Management\n";
        cout << "[3] Emergency Service Management\n";
        cout << "[4] Utility Monitoring\n";
        cout << "[5] Citizen Service Requests\n";
        cout << "[6] City Statistics\n";
        cout << "[7] Search and Sort Records\n";
        cout << "[8] System Information\n";
        cout << "[0] Exit\n";
        cout << "Choice: ";
        choice = readInt(0, 8);

        if (choice == 1) {
            roadMenu(city);
        } else if (choice == 2) {
            facilityMenu(city);
        } else if (choice == 3) {
            emergencyMenu(city);
        } else if (choice == 4) {
            utilityMenu(city);
        } else if (choice == 5) {
            requestMenu(city);
        } else if (choice == 6) {
            showStatistics(city);
        } else if (choice == 7) {
            searchSortMenu(city);
        } else if (choice == 8) {
            showSystemInformation(city);
        }
    } while (choice != 0);

    releaseCity(city);
    cout << "Utility array released with delete[] and pointer set to nullptr. Goodbye!\n";
    return 0;
}
