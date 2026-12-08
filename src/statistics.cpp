#include "modules.h"
#include <iostream>

using namespace std;

void showStatistics(const CityData& city) {
    int highTrafficRoads = 0;
    int availableUnits = 0;
    int pendingRequests = 0;
    int requestsInProgress = 0;
    int resolvedRequests = 0;
    for (int i = 0; i < city.roadCount; i++) {
        if (city.roads[i].traffic == "High") {
            highTrafficRoads++;
        }
    }
    for (int i = 0; i < city.emergencyCount; i++) {
        if (city.emergencies[i].availability == "Available") {
            availableUnits++;
        }
    }
    for (int i = 0; i < city.requestCount; i++) {
        if (city.requests[i].status == "Pending") {
            pendingRequests++;
        } else if (city.requests[i].status == "In Progress") {
            requestsInProgress++;
        } else if (city.requests[i].status == "Resolved") {
            resolvedRequests++;
        }
    }
    cout << "\nTotal roads: " << city.roadCount << "\nHigh-traffic roads: " << highTrafficRoads
         << "\nTotal public facilities: " << city.facilityCount
         << "\nTotal emergency units: " << city.emergencyCount
         << "\nAvailable units: " << availableUnits << "\nTotal utility records: " << city.utilityCount
         << "\nPending requests: " << pendingRequests
         << "\nIn Progress requests: " << requestsInProgress
         << "\nResolved requests: " << resolvedRequests << '\n';
}
