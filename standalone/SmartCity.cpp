#include <string>
#include <iostream>
#include <sstream>
#include <cctype>
#include <iomanip>

using namespace std;

// include/models.h
const int MAX_RECORDS = 100;
const int DISTRICT_COUNT = 5;

struct Road {
    int id;
    std::string name;
    std::string location;
    std::string traffic;
    std::string condition;
};
struct Facility {
    int id;
    std::string name;
    std::string type;
    std::string location;
    int capacity;
    std::string status;
};
struct Emergency {
    int id;
    std::string type;
    std::string location;
    std::string availability;
    std::string responseStatus;
};
struct Utility {
    int id;
    std::string type;
    std::string area;
    std::string status;
    double usage;
};
struct Request {
    int id;
    std::string requester;
    std::string category;
    std::string location;
    std::string priority;
    std::string status;
};

struct CityData {
    Road roads[MAX_RECORDS];
    int roadCount;
    Facility facilities[MAX_RECORDS];
    int facilityCount;
    Emergency emergencies[MAX_RECORDS];
    int emergencyCount;
    Utility* utilities;
    int utilityCount;
    int utilityCapacity;
    Request requests[MAX_RECORDS];
    int requestCount;
    int matrix[DISTRICT_COUNT][DISTRICT_COUNT];
    std::string districts[DISTRICT_COUNT];
};

// include/input.h
int readInt(int minimum, int maximum);
double readDouble(double minimum, double maximum);
std::string readRequired();
std::string readChoice(const std::string choices[], int size);
std::string toLower(std::string value);

// include/modules.h
void initializeCity(CityData& city, int utilityCapacity);
void showStatistics(const CityData& city);
void showSystemInformation(const CityData& city);
void releaseCity(CityData& city);

// include/module_menu.h
int menu(const std::string& title, bool showMatrixOption);

// include/algorithms.h
void searchSortMenu(CityData& city);
void sortModule(CityData& city, int module, int mode);
void matrixMenu(CityData& city);

// include/roads.h
void roadMenu(CityData& city);

// include/facilities.h
void facilityMenu(CityData& city);

// include/emergency.h
void emergencyMenu(CityData& city);

// include/utilities.h
void utilityMenu(CityData& city);

// include/requests.h
void requestMenu(CityData& city);

// src/input.cpp
string toLower(string value) {
    for (char& letter : value) {
        unsigned char character = letter;
        letter = static_cast<char>(tolower(character));
    }
    return value;
}

string readRequired() {
    while (true) {
        string value;
        getline(cin, value);

        for (unsigned char character : value) {
            if (!isspace(character)) {
                return value;
            }
        }
        cout << "Input cannot be empty. Try again: ";
    }
}

int readInt(int minimum, int maximum) {
    while (true) {
        string line = readRequired();
        // Read one number from the line and reject any extra text.
        istringstream input(line);
        int value;
        char extra;

        if ((input >> value) && !(input >> extra)) {
            if (value >= minimum && value <= maximum) {
                return value;
            }
        }
        cout << "Enter a whole number from " << minimum << " to " << maximum << ". Try again: ";
    }
}

double readDouble(double minimum, double maximum) {
    while (true) {
        string line = readRequired();
        istringstream input(line);
        double value;
        char extra;

        if ((input >> value) && !(input >> extra)) {
            if (value >= minimum && value <= maximum) {
                return value;
            }
        }
        cout << "Enter a number from " << minimum << " to " << maximum << ". Try again: ";
    }
}

string readChoice(const string choices[], int size) {
    while (true) {
        string value = readRequired();
        string lowerValue = toLower(value);
        for (int i = 0; i < size; i++) {
            if (lowerValue == toLower(choices[i])) {
                return choices[i];
            }
        }

        cout << "Valid values: ";
        for (int i = 0; i < size; i++) {
            if (i > 0) {
                cout << ", ";
            }
            cout << choices[i];
        }
        cout << ". Try again: ";
    }
}

// src/module_menu.cpp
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

// src/city.cpp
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

// src/statistics.cpp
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

// src/matrix.cpp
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

// src/roads.cpp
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

// src/facilities.cpp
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

// src/emergency.cpp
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

// src/utilities.cpp
const string UTILITY_STATUS[] = {"Normal", "Warning", "Outage"};

static int findUtility(const CityData& city, int id) {
    for (int i = 0; i < city.utilityCount; i++) {
        if (city.utilities[i].id == id) {
            return i;
        }
    }
    return -1;
}

static void printUtility(const Utility& utility) {
    cout << utility.id << " | " << utility.type << " | " << utility.area << " | "
         << utility.status << " | " << utility.usage << "%\n";
}

void utilityMenu(CityData& city) {
    while (true) {
        int choice = menu("UTILITY MONITORING (DYNAMIC ARRAY)", false);
        if (choice == 0) {
            return;
        }
        if (choice == 1) {
            if (city.utilityCount == city.utilityCapacity) {
                cout << "Dynamic array is full. Its allocated capacity remains fixed until "
                        "explicitly reallocated.\n";
                continue;
            }
            Utility utility;
            cout << "Utility ID: ";
            utility.id = readInt(1, 999999);
            if (findUtility(city, utility.id) >= 0) {
                cout << "Duplicate ID rejected.\n";
                continue;
            }
            cout << "Utility type: ";
            utility.type = readRequired();
            cout << "Area: ";
            utility.area = readRequired();
            cout << "Status (Normal/Warning/Outage): ";
            utility.status = readChoice(UTILITY_STATUS, 3);
            cout << "Usage (0-100): ";
            utility.usage = readDouble(0, 100);
            *(city.utilities + city.utilityCount) = utility;
            city.utilityCount++;
            cout << "Added using pointer arithmetic: *(utilities + index).\n";
        } else if (choice == 2) {
            if (city.utilityCount == 0) {
                cout << "No utility records.\n";
            } else {
                for (int i = 0; i < city.utilityCount; i++) {
                    Utility* utility = city.utilities + i;
                    cout << "Address " << utility << " -> ";
                    printUtility(*utility);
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
            int index = findUtility(city, id);
            if (index < 0) {
                cout << "Utility not found.\n";
                continue;
            }
            if (choice == 3) {
                Utility* utility = city.utilities + index;
                cout << "New type: ";
                utility->type = readRequired();
                cout << "New area: ";
                utility->area = readRequired();
                cout << "New status: ";
                utility->status = readChoice(UTILITY_STATUS, 3);
                cout << "New usage: ";
                utility->usage = readDouble(0, 100);
                cout << "Utility updated through pointer access.\n";
            } else if (choice == 4) {
                for (int j = index; j < city.utilityCount - 1; j++) {
                    *(city.utilities + j) = *(city.utilities + j + 1);
                }
                city.utilityCount--;
                cout << "Utility deleted.\n";
            } else {
                printUtility(*(city.utilities + index));
            }
        }
    }
}

// src/requests.cpp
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

// src/sorting.cpp
// mode 1 = ID, 2 = name-equivalent, 3 = status-equivalent
bool beforeRoad(const Road& a, const Road& b, int mode) {
    if (mode == 1)
        return a.id <= b.id;
    if (mode == 2)
        return toLower(a.name) <= toLower(b.name);
    return toLower(a.condition) <= toLower(b.condition);
}
bool beforeFacility(const Facility& a, const Facility& b, int mode) {
    if (mode == 1)
        return a.id <= b.id;
    if (mode == 2)
        return toLower(a.name) <= toLower(b.name);
    return toLower(a.status) <= toLower(b.status);
}
bool beforeEmergency(const Emergency& a, const Emergency& b, int mode) {
    if (mode == 1)
        return a.id <= b.id;
    if (mode == 2)
        return toLower(a.type) <= toLower(b.type);
    return toLower(a.responseStatus) <= toLower(b.responseStatus);
}
bool beforeUtility(const Utility& a, const Utility& b, int mode) {
    if (mode == 1)
        return a.id <= b.id;
    if (mode == 2)
        return toLower(a.type) <= toLower(b.type);
    return toLower(a.status) <= toLower(b.status);
}
bool beforeRequest(const Request& a, const Request& b, int mode) {
    if (mode == 1)
        return a.id <= b.id;
    if (mode == 2)
        return toLower(a.requester) <= toLower(b.requester);
    return toLower(a.status) <= toLower(b.status);
}

// Copy the two sorted halves, then merge them back into the original array.
void mergeRoad(Road records[], int left, int mid, int right, int mode) {
    int leftSize = mid - left + 1;
    int rightSize = right - mid;
    Road* leftRecords = new Road[leftSize];
    Road* rightRecords = new Road[rightSize];

    for (int i = 0; i < leftSize; i++) {
        leftRecords[i] = records[left + i];
    }
    for (int i = 0; i < rightSize; i++) {
        rightRecords[i] = records[mid + 1 + i];
    }

    int leftIndex = 0;
    int rightIndex = 0;
    int writeIndex = left;
    while (leftIndex < leftSize && rightIndex < rightSize) {
        if (beforeRoad(leftRecords[leftIndex], rightRecords[rightIndex], mode)) {
            records[writeIndex] = leftRecords[leftIndex];
            leftIndex++;
        } else {
            records[writeIndex] = rightRecords[rightIndex];
            rightIndex++;
        }
        writeIndex++;
    }

    while (leftIndex < leftSize) {
        records[writeIndex] = leftRecords[leftIndex];
        leftIndex++;
        writeIndex++;
    }
    while (rightIndex < rightSize) {
        records[writeIndex] = rightRecords[rightIndex];
        rightIndex++;
        writeIndex++;
    }

    delete[] leftRecords;
    delete[] rightRecords;
}

void mergeSortRoad(Road records[], int left, int right, int mode) {
    if (left >= right) {
        return;
    }

    int mid = left + (right - left) / 2;
    mergeSortRoad(records, left, mid, mode);
    mergeSortRoad(records, mid + 1, right, mode);
    mergeRoad(records, left, mid, right, mode);
}

void mergeFacility(Facility records[], int left, int mid, int right, int mode) {
    int leftSize = mid - left + 1;
    int rightSize = right - mid;
    Facility* leftRecords = new Facility[leftSize];
    Facility* rightRecords = new Facility[rightSize];

    for (int i = 0; i < leftSize; i++) {
        leftRecords[i] = records[left + i];
    }
    for (int i = 0; i < rightSize; i++) {
        rightRecords[i] = records[mid + 1 + i];
    }

    int leftIndex = 0;
    int rightIndex = 0;
    int writeIndex = left;
    while (leftIndex < leftSize && rightIndex < rightSize) {
        if (beforeFacility(leftRecords[leftIndex], rightRecords[rightIndex], mode)) {
            records[writeIndex] = leftRecords[leftIndex];
            leftIndex++;
        } else {
            records[writeIndex] = rightRecords[rightIndex];
            rightIndex++;
        }
        writeIndex++;
    }

    while (leftIndex < leftSize) {
        records[writeIndex] = leftRecords[leftIndex];
        leftIndex++;
        writeIndex++;
    }
    while (rightIndex < rightSize) {
        records[writeIndex] = rightRecords[rightIndex];
        rightIndex++;
        writeIndex++;
    }

    delete[] leftRecords;
    delete[] rightRecords;
}

void mergeSortFacility(Facility records[], int left, int right, int mode) {
    if (left >= right) {
        return;
    }

    int mid = left + (right - left) / 2;
    mergeSortFacility(records, left, mid, mode);
    mergeSortFacility(records, mid + 1, right, mode);
    mergeFacility(records, left, mid, right, mode);
}

void mergeEmergency(Emergency records[], int left, int mid, int right, int mode) {
    int leftSize = mid - left + 1;
    int rightSize = right - mid;
    Emergency* leftRecords = new Emergency[leftSize];
    Emergency* rightRecords = new Emergency[rightSize];

    for (int i = 0; i < leftSize; i++) {
        leftRecords[i] = records[left + i];
    }
    for (int i = 0; i < rightSize; i++) {
        rightRecords[i] = records[mid + 1 + i];
    }

    int leftIndex = 0;
    int rightIndex = 0;
    int writeIndex = left;
    while (leftIndex < leftSize && rightIndex < rightSize) {
        if (beforeEmergency(leftRecords[leftIndex], rightRecords[rightIndex], mode)) {
            records[writeIndex] = leftRecords[leftIndex];
            leftIndex++;
        } else {
            records[writeIndex] = rightRecords[rightIndex];
            rightIndex++;
        }
        writeIndex++;
    }

    while (leftIndex < leftSize) {
        records[writeIndex] = leftRecords[leftIndex];
        leftIndex++;
        writeIndex++;
    }
    while (rightIndex < rightSize) {
        records[writeIndex] = rightRecords[rightIndex];
        rightIndex++;
        writeIndex++;
    }

    delete[] leftRecords;
    delete[] rightRecords;
}

void mergeSortEmergency(Emergency records[], int left, int right, int mode) {
    if (left >= right) {
        return;
    }

    int mid = left + (right - left) / 2;
    mergeSortEmergency(records, left, mid, mode);
    mergeSortEmergency(records, mid + 1, right, mode);
    mergeEmergency(records, left, mid, right, mode);
}

void mergeUtility(Utility records[], int left, int mid, int right, int mode) {
    int leftSize = mid - left + 1;
    int rightSize = right - mid;
    Utility* leftRecords = new Utility[leftSize];
    Utility* rightRecords = new Utility[rightSize];

    for (int i = 0; i < leftSize; i++) {
        leftRecords[i] = records[left + i];
    }
    for (int i = 0; i < rightSize; i++) {
        rightRecords[i] = records[mid + 1 + i];
    }

    int leftIndex = 0;
    int rightIndex = 0;
    int writeIndex = left;
    while (leftIndex < leftSize && rightIndex < rightSize) {
        if (beforeUtility(leftRecords[leftIndex], rightRecords[rightIndex], mode)) {
            records[writeIndex] = leftRecords[leftIndex];
            leftIndex++;
        } else {
            records[writeIndex] = rightRecords[rightIndex];
            rightIndex++;
        }
        writeIndex++;
    }

    while (leftIndex < leftSize) {
        records[writeIndex] = leftRecords[leftIndex];
        leftIndex++;
        writeIndex++;
    }
    while (rightIndex < rightSize) {
        records[writeIndex] = rightRecords[rightIndex];
        rightIndex++;
        writeIndex++;
    }

    delete[] leftRecords;
    delete[] rightRecords;
}

void mergeSortUtility(Utility records[], int left, int right, int mode) {
    if (left >= right) {
        return;
    }

    int mid = left + (right - left) / 2;
    mergeSortUtility(records, left, mid, mode);
    mergeSortUtility(records, mid + 1, right, mode);
    mergeUtility(records, left, mid, right, mode);
}

void mergeRequest(Request records[], int left, int mid, int right, int mode) {
    int leftSize = mid - left + 1;
    int rightSize = right - mid;
    Request* leftRecords = new Request[leftSize];
    Request* rightRecords = new Request[rightSize];

    for (int i = 0; i < leftSize; i++) {
        leftRecords[i] = records[left + i];
    }
    for (int i = 0; i < rightSize; i++) {
        rightRecords[i] = records[mid + 1 + i];
    }

    int leftIndex = 0;
    int rightIndex = 0;
    int writeIndex = left;
    while (leftIndex < leftSize && rightIndex < rightSize) {
        if (beforeRequest(leftRecords[leftIndex], rightRecords[rightIndex], mode)) {
            records[writeIndex] = leftRecords[leftIndex];
            leftIndex++;
        } else {
            records[writeIndex] = rightRecords[rightIndex];
            rightIndex++;
        }
        writeIndex++;
    }

    while (leftIndex < leftSize) {
        records[writeIndex] = leftRecords[leftIndex];
        leftIndex++;
        writeIndex++;
    }
    while (rightIndex < rightSize) {
        records[writeIndex] = rightRecords[rightIndex];
        rightIndex++;
        writeIndex++;
    }

    delete[] leftRecords;
    delete[] rightRecords;
}

void mergeSortRequest(Request records[], int left, int right, int mode) {
    if (left >= right) {
        return;
    }

    int mid = left + (right - left) / 2;
    mergeSortRequest(records, left, mid, mode);
    mergeSortRequest(records, mid + 1, right, mode);
    mergeRequest(records, left, mid, right, mode);
}

void sortModule(CityData& c, int module, int mode) {
    if (module == 1)
        mergeSortRoad(c.roads, 0, c.roadCount - 1, mode);
    else if (module == 2)
        mergeSortFacility(c.facilities, 0, c.facilityCount - 1, mode);
    else if (module == 3)
        mergeSortEmergency(c.emergencies, 0, c.emergencyCount - 1, mode);
    else if (module == 4)
        mergeSortUtility(c.utilities, 0, c.utilityCount - 1, mode);
    else
        mergeSortRequest(c.requests, 0, c.requestCount - 1, mode);
}

// src/search.cpp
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

// src/main.cpp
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
