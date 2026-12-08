#include "algorithms.h"
#include "input.h"
#include <iostream>

using namespace std;

int countFor(const CityData& c, int module) {
    if (module == 1)
        return c.roadCount;
    if (module == 2)
        return c.facilityCount;
    if (module == 3)
        return c.emergencyCount;
    if (module == 4)
        return c.utilityCount;
    return c.requestCount;
}
int idAt(const CityData& c, int module, int index) {
    if (module == 1)
        return c.roads[index].id;
    if (module == 2)
        return c.facilities[index].id;
    if (module == 3)
        return c.emergencies[index].id;
    if (module == 4)
        return c.utilities[index].id;
    return c.requests[index].id;
}

int linearSearch(const CityData& c, int module, int target) {
    int count = countFor(c, module);
    for (int i = 0; i < count; i++) {
        if (idAt(c, module, i) == target) {
            return i;
        }
    }
    return -1;
}

int binarySearch(const CityData& c, int module, int target) {
    int low = 0;
    int high = countFor(c, module) - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        int middleId = idAt(c, module, mid);
        if (middleId == target) {
            return mid;
        }
        if (target < middleId) {
            high = mid - 1;
        } else {
            low = mid + 1;
        }
    }
    return -1;
}

void searchSortMenu(CityData& c) {
    while (true) {
        cout << "\n=== SEARCH AND SORT CENTER ===\n"
             << "[1] Linear Search\n"
             << "[2] Binary Search\n"
             << "[3] Sort by ID\n"
             << "[4] Sort by Name\n"
             << "[5] Sort by Status\n"
             << "[0] Back\n";
        cout << "Choice: ";
        int action = readInt(0, 5);
        if (action == 0) {
            return;
        }
        cout << "Modules: [1] Roads [2] Facilities [3] Emergency [4] Utilities [5] Requests "
                "[0] Cancel\n";
        cout << "Module: ";
        int module = readInt(0, 5);
        if (module == 0) {
            continue;
        }
        int count = countFor(c, module);
        if (count == 0) {
            cout << "Selected module is empty.\n";
            continue;
        }
        if (action == 1) {
            cout << "Target ID: ";
            int target = readInt(1, 999999);
            int result = linearSearch(c, module, target);
            if (result < 0)
                cout << "Not found.\n";
            else
                cout << "Found at zero-based index " << result << ".\n";
            cout << "Sequential Linear Search is O(n).\n";
        } else if (action == 2) {
            sortModule(c, module, 1);
            cout << "Target ID: ";
            int target = readInt(1, 999999);
            int result = binarySearch(c, module, target);
            if (result < 0)
                cout << "Not found.\n";
            else
                cout << "Found at zero-based index " << result << ".\n";
            cout << "ID Merge Sort preparation is O(n log n); iterative Binary Search itself "
                    "is O(log n).\n";
        } else {
            // Menu choices 3, 4 and 5 map to sort modes 1, 2 and 3.
            int mode = action - 2;
            if (mode == 2) {
                if (module == 3)
                    cout << "Name-equivalent field: Unit Type.\n";
                else if (module == 4)
                    cout << "Name-equivalent field: Utility Type.\n";
                else if (module == 5)
                    cout << "Name-equivalent field: Requester Name.\n";
            }
            if (mode == 3) {
                if (module == 1)
                    cout << "Status-equivalent field: Road Condition.\n";
                else if (module == 3)
                    cout << "Status field: Response Status.\n";
            }
            sortModule(c, module, mode);
            cout << "Complete records sorted by Merge Sort in O(n log n) time using O(n) "
                    "temporary auxiliary memory.\n";
        }
    }
}
