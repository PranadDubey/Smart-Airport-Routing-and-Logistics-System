#include <iostream>
#include <vector>
#include <string>

using namespace std;

struct Flight {
    string id;
    int arrivalTime;
    int passengerPriority;
    int riskCategory;
};

bool compare(const Flight &a, const Flight &b) {
    if (a.arrivalTime != b.arrivalTime)
        return a.arrivalTime < b.arrivalTime;
    if (a.passengerPriority != b.passengerPriority)
        return a.passengerPriority < b.passengerPriority;
    return a.riskCategory < b.riskCategory;
}

void merge(vector<Flight>& flights, int left, int mid, int right) {
    vector<Flight> leftArr(flights.begin() + left, flights.begin() + mid + 1);
    vector<Flight> rightArr(flights.begin() + mid + 1, flights.begin() + right + 1);

    int i = 0, j = 0, k = left;
    while (i < leftArr.size() && j < rightArr.size()) {
        if (compare(leftArr[i], rightArr[j])) {
            flights[k++] = leftArr[i++];
        } else {
            flights[k++] = rightArr[j++];
        }
    }

    while (i < leftArr.size()) flights[k++] = leftArr[i++];
    while (j < rightArr.size()) flights[k++] = rightArr[j++];
}

void mergeSort(vector<Flight>& flights, int left, int right) {
    if (left < right) {
        int mid = (left + right) / 2;
        mergeSort(flights, left, mid);
        mergeSort(flights, mid + 1, right);
        merge(flights, left, mid, right);
    }
}

void displayFlights(const vector<Flight>& flights) {
    cout << "Sorted Flight Allocations (by Arrival Time, Priority, Risk):\n";
    for (const auto& flight : flights) {
        cout << "Flight " << flight.id
             << " | Arrival: " << flight.arrivalTime
             << " | Priority: " << flight.passengerPriority
             << " | Risk: " << flight.riskCategory << "\n";
    }
}

int main() {
    vector<Flight> flights = {
        {"AI101", 540, 2, 3},   // 9:00 am
        {"BA202", 525, 1, 2},   // 8:45 am
        {"DL303", 540, 1, 1},   // 9:00 am
        {"UA404", 600, 3, 4},   // 10:00 am
        {"AF505", 540, 2, 2},   // 9:00 am
        {"QF606", 525, 2, 1},   // 8:45 am
    };

    mergeSort(flights, 0, flights.size() - 1);
    displayFlights(flights);
    return 0;
}
