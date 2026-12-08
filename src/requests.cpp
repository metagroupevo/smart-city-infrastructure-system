#include "requests.h"
#include "input.h"
#include "module_menu.h"
#include <iostream>

using namespace std;

const string PRIORITY[] = {"Low", "Medium", "High", "Critical"};
const string REQUEST_STATUS[] = {"Pending", "In Progress", "Resolved"};

static int findRequest(const CityData& city, int id) {
    for (int i = 0; i < city.requestCount; i++) {
        if (city.requests[i].id == id) {
            return i;
        }
    }
    return -1;
}

static void printRequest(const Request& request) {
    cout << request.id << " | " << request.requester << " | " << request.category << " | "
         << request.location << " | " << request.priority << " | " << request.status << '\n';
}

void requestMenu(CityData& city) {
    while (true) {
        int choice = menu("CITIZEN SERVICE REQUESTS", false);
        if (choice == 0) {
            return;
        }
        if (choice == 1) {
            if (city.requestCount == MAX_RECORDS) {
                cout << "Request array is full.\n";
                continue;
            }
            Request request;
            cout << "Request ID: ";
            request.id = readInt(1, 999999);
            if (findRequest(city, request.id) >= 0) {
                cout << "Duplicate ID rejected.\n";
                continue;
            }
            cout << "Requester name: ";
            request.requester = readRequired();
            cout << "Category: ";
            request.category = readRequired();
            cout << "Location: ";
            request.location = readRequired();
            cout << "Priority (Low/Medium/High/Critical): ";
            request.priority = readChoice(PRIORITY, 4);
            cout << "Status (Pending/In Progress/Resolved): ";
            request.status = readChoice(REQUEST_STATUS, 3);
            city.requests[city.requestCount] = request;
            city.requestCount++;
            cout << "Request added.\n";
        } else if (choice == 2) {
            if (city.requestCount == 0) {
                cout << "No requests.\n";
            } else {
                for (int i = 0; i < city.requestCount; i++) {
                    printRequest(city.requests[i]);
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
            int index = findRequest(city, id);
            if (index < 0) {
                cout << "Request not found.\n";
                continue;
            }
            if (choice == 3) {
                Request& request = city.requests[index];
                cout << "New requester: ";
                request.requester = readRequired();
                cout << "New category: ";
                request.category = readRequired();
                cout << "New location: ";
                request.location = readRequired();
                cout << "New priority: ";
                request.priority = readChoice(PRIORITY, 4);
                cout << "New status: ";
                request.status = readChoice(REQUEST_STATUS, 3);
                cout << "Request updated.\n";
            } else if (choice == 4) {
                for (int j = index; j < city.requestCount - 1; j++) {
                    city.requests[j] = city.requests[j + 1];
                }
                city.requestCount--;
                cout << "Request deleted.\n";
            } else {
                printRequest(city.requests[index]);
            }
        }
    }
}
