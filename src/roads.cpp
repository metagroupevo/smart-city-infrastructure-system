#include "roads.h"
#include "algorithms.h"
#include "input.h"
#include "module_menu.h"
#include <iostream>

using namespace std;

const string TRAFFIC[] = {"Low", "Medium", "High"};
const string ROAD_CONDITION[] = {"Good", "Fair", "Poor", "Closed"};

static int findRoad(const CityData& city, int id) {
    for (int i = 0; i < city.roadCount; i++) {
        if (city.roads[i].id == id) {
            return i;
        }
    }
    return -1;
}

static void printRoad(const Road& road) {
    cout << road.id << " | " << road.name << " | " << road.location << " | " << road.traffic << " | "
         << road.condition << '\n';
}

void roadMenu(CityData& city) {
    while (true) {
        int choice = menu("ROAD & TRANSPORTATION", true);
        if (choice == 0) {
            return;
        }
        if (choice == 1) {
            if (city.roadCount == MAX_RECORDS) {
                cout << "Road array is full.\n";
                continue;
            }
            Road road;
            cout << "Road ID: ";
            road.id = readInt(1, 999999);
            if (findRoad(city, road.id) >= 0) {
                cout << "Duplicate ID rejected.\n";
                continue;
            }
            cout << "Road name: ";
            road.name = readRequired();
            cout << "Location: ";
            road.location = readRequired();
            cout << "Traffic (Low/Medium/High): ";
            road.traffic = readChoice(TRAFFIC, 3);
            cout << "Condition (Good/Fair/Poor/Closed): ";
            road.condition = readChoice(ROAD_CONDITION, 4);
            cout << "Insertion position (1 to count+1): ";
            int position = readInt(1, city.roadCount + 1);
            int index = position - 1;
            for (int i = city.roadCount; i > index; i--) {
                city.roads[i] = city.roads[i - 1];
            }
            city.roads[index] = road;
            city.roadCount++;
            cout << "Road inserted; later records shifted right.\n";
        } else if (choice == 2) {
            if (city.roadCount == 0) {
                cout << "No roads.\n";
            } else {
                for (int i = 0; i < city.roadCount; i++) {
                    printRoad(city.roads[i]);
                }
            }
        } else if (choice == 3) {
            cout << "ID to update: ";
            int id = readInt(1, 999999);
            int index = findRoad(city, id);
            if (index < 0) {
                cout << "Road not found.\n";
                continue;
            }
            Road* pointer = &city.roads[index];
            cout << "Address (&record): " << pointer
                 << "; dereferenced ID ((*pointer).id): " << (*pointer).id << '\n';
            cout << "New name: ";
            pointer->name = readRequired();
            cout << "New location: ";
            pointer->location = readRequired();
            cout << "Traffic: ";
            pointer->traffic = readChoice(TRAFFIC, 3);
            cout << "Condition: ";
            pointer->condition = readChoice(ROAD_CONDITION, 4);
            cout << "Road updated.\n";
        } else if (choice == 4) {
            cout << "ID to delete: ";
            int id = readInt(1, 999999);
            int index = findRoad(city, id);
            if (index < 0) {
                cout << "Road not found.\n";
                continue;
            }
            for (int i = index; i < city.roadCount - 1; i++) {
                city.roads[i] = city.roads[i + 1];
            }
            city.roadCount--;
            cout << "Road deleted; later records shifted left.\n";
        } else if (choice == 5) {
            cout << "ID to search: ";
            int id = readInt(1, 999999);
            int index = findRoad(city, id);
            if (index < 0) {
                cout << "Road not found.\n";
            } else {
                printRoad(city.roads[index]);
            }
        } else {
            matrixMenu(city);
        }
    }
}
