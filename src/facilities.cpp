#include "facilities.h"
#include "input.h"
#include "module_menu.h"
#include <iostream>

using namespace std;

const string FACILITY_STATUS[] = {"Operational", "Maintenance", "Closed"};

static int findFacility(const CityData& city, int id) {
    for (int i = 0; i < city.facilityCount; i++) {
        if (city.facilities[i].id == id) {
            return i;
        }
    }
    return -1;
}

static void printFacility(const Facility& facility) {
    cout << facility.id << " | " << facility.name << " | " << facility.type << " | "
         << facility.location << " | " << facility.capacity << " | " << facility.status << '\n';
}

void facilityMenu(CityData& city) {
    while (true) {
        int choice = menu("PUBLIC FACILITIES", false);
        if (choice == 0) {
            return;
        }
        if (choice == 1) {
            if (city.facilityCount == MAX_RECORDS) {
                cout << "Facility array is full.\n";
                continue;
            }
            Facility facility;
            cout << "Facility ID: ";
            facility.id = readInt(1, 999999);
            if (findFacility(city, facility.id) >= 0) {
                cout << "Duplicate ID rejected.\n";
                continue;
            }
            cout << "Facility name: ";
            facility.name = readRequired();
            cout << "Type: ";
            facility.type = readRequired();
            cout << "Location: ";
            facility.location = readRequired();
            cout << "Capacity: ";
            facility.capacity = readInt(0, 1000000);
            cout << "Status (Operational/Maintenance/Closed): ";
            facility.status = readChoice(FACILITY_STATUS, 3);
            city.facilities[city.facilityCount] = facility;
            city.facilityCount++;
            cout << "Facility added.\n";
        } else if (choice == 2) {
            if (city.facilityCount == 0) {
                cout << "No facilities.\n";
            } else {
                for (int i = 0; i < city.facilityCount; i++) {
                    printFacility(city.facilities[i]);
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
            int index = findFacility(city, id);
            if (index < 0) {
                cout << "Facility not found.\n";
                continue;
            }
            if (choice == 3) {
                Facility& facility = city.facilities[index];
                cout << "New name: ";
                facility.name = readRequired();
                cout << "New type: ";
                facility.type = readRequired();
                cout << "New location: ";
                facility.location = readRequired();
                cout << "New capacity: ";
                facility.capacity = readInt(0, 1000000);
                cout << "New status: ";
                facility.status = readChoice(FACILITY_STATUS, 3);
                cout << "Facility updated.\n";
            } else if (choice == 4) {
                for (int j = index; j < city.facilityCount - 1; j++) {
                    city.facilities[j] = city.facilities[j + 1];
                }
                city.facilityCount--;
                cout << "Facility deleted.\n";
            } else {
                printFacility(city.facilities[index]);
            }
        }
    }
}
