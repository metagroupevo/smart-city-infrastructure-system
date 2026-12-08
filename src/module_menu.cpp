#include "module_menu.h"
#include "input.h"
#include <iostream>

using namespace std;

int menu(const string& title, bool showMatrixOption) {
    cout << "\n=== " << title << " ===\n";
    cout << "[1] Add\n";
    cout << "[2] Display All\n";
    cout << "[3] Update\n";
    cout << "[4] Delete\n";
    cout << "[5] Search by ID\n";

    int maxChoice = 5;
    if (showMatrixOption) {
        cout << "[6] District Connectivity Matrix\n";
        maxChoice = 6;
    }
    cout << "[0] Back\n";
    cout << "Choice: ";
    return readInt(0, maxChoice);
}
