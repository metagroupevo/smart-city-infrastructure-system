#include "modules.h"
#include <iostream>

using namespace std;

void initializeCity(CityData& city, int capacity) {
    city.roadCount = 0;
    city.facilityCount = 0;
    city.emergencyCount = 0;
    city.utilityCount = 0;
    city.requestCount = 0;
    city.utilityCapacity = capacity;
    city.utilities = new Utility[capacity];
    city.districts[0] = "D1-Central";
    city.districts[1] = "D2-North";
    city.districts[2] = "D3-South";
    city.districts[3] = "D4-East";
    city.districts[4] = "D5-West";
    for (int row = 0; row < DISTRICT_COUNT; row++) {
        for (int column = 0; column < DISTRICT_COUNT; column++) {
            city.matrix[row][column] = 0;
        }
    }
}

void showSystemInformation(const CityData& city) {
    cout
        << "\nStructures store complete city records. Fixed arrays have capacity 100.\n"
        << "Utility Monitoring uses new[] with count/capacity " << city.utilityCount << '/'
        << city.utilityCapacity << ".\n"
        << "Utility base address: " << city.utilities << "\n"
        << "array[i] and *(array+i) access the same element. Pointer arithmetic advances by one "
           "complete Utility object.\n"
        << "new creates one object and uses delete; new[] creates an array and must use delete[].\n"
        << "Using memory after delete[] is invalid. Forgetting delete[] causes a memory leak.\n"
        << "Traffic: Low/Medium/High. Request status: Pending/In Progress/Resolved.\n";
}

void releaseCity(CityData& city) {
    delete[] city.utilities;
    city.utilities = nullptr;
    city.utilityCount = 0;
    city.utilityCapacity = 0;
}
