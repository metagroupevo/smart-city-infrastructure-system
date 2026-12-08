#include "emergency.h"
#include "input.h"
#include "module_menu.h"
#include <iostream>

using namespace std;

const string AVAILABILITY[] = {"Available", "Unavailable"};
const string RESPONSE_STATUS[] = {"Ready", "Responding", "Returning"};

static int findEmergency(const CityData& city, int id) {
    for (int i = 0; i < city.emergencyCount; i++) {
        if (city.emergencies[i].id == id) {
            return i;
        }
    }
    return -1;
}

static void printEmergency(const Emergency& unit) {
    cout << unit.id << " | " << unit.type << " | " << unit.location << " | "
         << unit.availability << " | " << unit.responseStatus << '\n';
}

void emergencyMenu(CityData& city) {
    while (true) {
        int choice = menu("EMERGENCY SERVICES", false);
        if (choice == 0) {
            return;
        }
        if (choice == 1) {
            if (city.emergencyCount == MAX_RECORDS) {
                cout << "Emergency array is full.\n";
                continue;
            }
            Emergency unit;
            cout << "Unit ID: ";
            unit.id = readInt(1, 999999);
            if (findEmergency(city, unit.id) >= 0) {
                cout << "Duplicate ID rejected.\n";
                continue;
            }
            cout << "Unit type: ";
            unit.type = readRequired();
            cout << "Location: ";
            unit.location = readRequired();
            cout << "Availability (Available/Unavailable): ";
            unit.availability = readChoice(AVAILABILITY, 2);
            cout << "Response (Ready/Responding/Returning): ";
            unit.responseStatus = readChoice(RESPONSE_STATUS, 3);
            city.emergencies[city.emergencyCount] = unit;
            city.emergencyCount++;
            cout << "Unit added.\n";
        } else if (choice == 2) {
            if (city.emergencyCount == 0) {
                cout << "No emergency units.\n";
            } else {
                for (int i = 0; i < city.emergencyCount; i++) {
                    printEmergency(city.emergencies[i]);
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
            int index = findEmergency(city, id);
            if (index < 0) {
                cout << "Unit not found.\n";
                continue;
            }
            if (choice == 3) {
                Emergency& unit = city.emergencies[index];
                cout << "New type: ";
                unit.type = readRequired();
                cout << "New location: ";
                unit.location = readRequired();
                cout << "Availability: ";
                unit.availability = readChoice(AVAILABILITY, 2);
                cout << "Response: ";
                unit.responseStatus = readChoice(RESPONSE_STATUS, 3);
                cout << "Unit updated.\n";
            } else if (choice == 4) {
                for (int j = index; j < city.emergencyCount - 1; j++) {
                    city.emergencies[j] = city.emergencies[j + 1];
                }
                city.emergencyCount--;
                cout << "Unit deleted.\n";
            } else {
                printEmergency(city.emergencies[index]);
            }
        }
    }
}
