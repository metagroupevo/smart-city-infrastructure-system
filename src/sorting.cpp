#include "algorithms.h"
#include "input.h"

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
