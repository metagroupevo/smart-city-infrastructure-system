#include "algorithms.h"
#include "input.h"
#include <iomanip>
#include <iostream>

using namespace std;

void matrixMenu(CityData& city) {
    while (true) {
        cout << "\nRows and columns are fixed district identifiers. 0=no direct connection; "
                "1=direct connection.\n"
             << "[1] Display Matrix\n[2] Update Connection\n[3] Count Each Row's "
                "Connections\n[0] Back\n";
        cout << "Choice: ";
        int choice = readInt(0, 3);
        if (choice == 0) {
            return;
        }
        if (choice == 1) {
            cout << setw(14) << "";
            for (int column = 0; column < DISTRICT_COUNT; column++) {
                cout << setw(4) << column;
            }
            cout << '\n';
            for (int row = 0; row < DISTRICT_COUNT; row++) {
                cout << setw(14) << city.districts[row];
                for (int column = 0; column < DISTRICT_COUNT; column++) {
                    cout << setw(4) << city.matrix[row][column];
                }
                cout << '\n';
            }
            cout << "Nested loops visit rows then columns, matching C++ row-major storage.\n";
        } else if (choice == 2) {
            for (int i = 0; i < DISTRICT_COUNT; i++) {
                cout << i << " = " << city.districts[i] << '\n';
            }
            cout << "First district index: ";
            int firstDistrict = readInt(0, DISTRICT_COUNT - 1);
            cout << "Second district index: ";
            int secondDistrict = readInt(0, DISTRICT_COUNT - 1);
            if (firstDistrict == secondDistrict) {
                cout << "A district cannot connect to itself.\n";
                continue;
            }
            cout << "Connection (0 or 1): ";
            int connection = readInt(0, 1);
            city.matrix[firstDistrict][secondDistrict] = connection;
            city.matrix[secondDistrict][firstDistrict] = connection;
            cout << "Both symmetric cells were updated.\n";
        } else {
            for (int row = 0; row < DISTRICT_COUNT; row++) {
                int total = 0;
                for (int column = 0; column < DISTRICT_COUNT; column++) {
                    total += city.matrix[row][column];
                }
                cout << city.districts[row] << ": " << total << " direct connection(s)\n";
            }
            cout << "One row costs O(D); processing all rows costs O(D^2).\n";
        }
    }
}
