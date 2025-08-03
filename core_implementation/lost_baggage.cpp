#include <iostream>
#include <unordered_map>
#include <string>

using namespace std;

struct BaggageNode {
    int baggageID;
    string passengerName;
    string checkpoint;
    BaggageNode* prev;
    BaggageNode* next;

    BaggageNode(int id, string name, string chk)
        : baggageID(id), passengerName(name), checkpoint(chk), prev(nullptr), next(nullptr) {}
};

class LostBaggageTracker {
private:
    BaggageNode* head;
    BaggageNode* tail;
    unordered_map<int, BaggageNode*> baggageMap;

public:
    LostBaggageTracker() {
        head = nullptr;
        tail = nullptr;
    }

    void insertBaggage(int id, string name, string checkpoint) {
        if (baggageMap.find(id) != baggageMap.end()) {
            cout << "Baggage ID " << id << " already exists!\n";
            return;
        }
        BaggageNode* newNode = new BaggageNode(id, name, checkpoint);
        baggageMap[id] = newNode;

        if (!head) {
            head = tail = newNode;
        } else {
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }
    }

    void deleteBaggage(int id) {
        if (baggageMap.find(id) == baggageMap.end()) {
            cout << "Baggage ID " << id << " not found!\n";
            return;
        }

        BaggageNode* node = baggageMap[id];

        if (node->prev) node->prev->next = node->next;
        else head = node->next;

        if (node->next) node->next->prev = node->prev;
        else tail = node->prev;

        baggageMap.erase(id);
        delete node;
    }

    void searchBaggage(int id) {
        if (baggageMap.find(id) == baggageMap.end()) {
            cout << "Baggage ID " << id << " not found!\n";
            return;
        }

        BaggageNode* node = baggageMap[id];
        cout << "Found: [ID: " << node->baggageID
             << ", Name: " << node->passengerName
             << ", Checkpoint: " << node->checkpoint << "]\n";
    }

    void displayAll() {
        cout << "All baggage in flow order:\n";
        BaggageNode* curr = head;
        while (curr) {
            cout << "[ID: " << curr->baggageID
                 << ", Name: " << curr->passengerName
                 << ", Checkpoint: " << curr->checkpoint << "]\n";
            curr = curr->next;
        }
        cout << endl;
    }

    ~LostBaggageTracker() {
        BaggageNode* curr = head;
        while (curr) {
            BaggageNode* next = curr->next;
            delete curr;
            curr = next;
        }
    }
};

int main() {
    LostBaggageTracker tracker;

    //dummy baggage entries
    tracker.insertBaggage(201, "Alice", "Security Scan");
    tracker.insertBaggage(202, "Bob", "Loading Dock");
    tracker.insertBaggage(203, "Charlie", "Baggage Carousel");
    tracker.insertBaggage(204, "Diana", "Customs Clearance");
    tracker.insertBaggage(205, "Ethan", "Security Scan");

    tracker.displayAll();

    tracker.deleteBaggage(202);

    tracker.displayAll();

    tracker.searchBaggage(203);

    return 0;
}
