#include <iostream>
#include <unordered_map>
#include <vector>
#include <string>
#include <ctime>

struct BaggageEvent {
    int baggageId;
    std::string location;
    std::string status;
    time_t timestamp;
    BaggageEvent* next; 
};

std::unordered_map<int, BaggageEvent*> baggageHistory;

std::string getTimeString(time_t t) {
    char buffer[64];
    struct tm* timeinfo = localtime(&t);
    strftime(buffer, sizeof(buffer), "%a %b %d %Y %H:%M:%S", timeinfo);
    return std::string(buffer);
}


void addSnapshot(int baggageId, const std::string& location, const std::string& status) {
    time_t now = time(nullptr);
    BaggageEvent* prev = baggageHistory[baggageId];

    BaggageEvent* newEvent = new BaggageEvent{
        baggageId,
        location,
        status,
        now,
        prev
    };

    baggageHistory[baggageId] = newEvent;
    std::cout << "Snapshot added for Baggage ID " << baggageId << " at " << location << " with status " << status << "\n";
}

void viewHistory(int baggageId) {
    if (baggageHistory.find(baggageId) == baggageHistory.end()) {
        std::cout << "No record found for Baggage ID " << baggageId << "\n";
        return;
    }

    std::cout << "History for Baggage ID " << baggageId << ":\n";
    BaggageEvent* curr = baggageHistory[baggageId];
    while (curr) {
        std::cout << " - " << getTimeString(curr->timestamp) << " | Location: " << curr->location
                  << ", Status: " << curr->status << "\n";
        curr = curr->next;
    }
}

int main() {
    //dummy data
    addSnapshot(101, "Chennai", "Checked-In");
    addSnapshot(101, "Mumbai", "Security Cleared");
    addSnapshot(101, "Dubai", "In Transit");
    addSnapshot(102, "Delhi", "Checked-In");
    addSnapshot(102, "Frankfurt", "Delayed");

    std::cout << "\n";

    viewHistory(101);
    std::cout << "\n";
    viewHistory(102);
    std::cout << "\n";
    viewHistory(999);

    return 0;
}
