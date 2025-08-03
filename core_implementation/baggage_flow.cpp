#include <iostream>
#include <queue>
#include <string>
using namespace std;

struct Baggage {
    int baggageID;
    string passengerName;
    int passengerPriority; // 1 = First, 2 = Business, 3 = Economy
    int baggageType;       // 1 = Fragile, 2 = Regular
    int securityRisk;      // 1 = High, 2 = Medium, 3 = Low
    int urgencyScore;

    Baggage* left;
    Baggage* right;

    Baggage(int id, string name, int priority, int type, int risk)
        : baggageID(id), passengerName(name), passengerPriority(priority),
          baggageType(type), securityRisk(risk), left(nullptr), right(nullptr) {
        urgencyScore = (passengerPriority * 3) + (baggageType * 2) + securityRisk;
    }
};

struct CompareUrgency {
    bool operator()(Baggage* a, Baggage* b) {
        return a->urgencyScore > b->urgencyScore;
    }
};

Baggage* insertBST(Baggage* root, Baggage* node) {
    if (!root) return node;
    if (node->baggageID < root->baggageID)
        root->left = insertBST(root->left, node);
    else
        root->right = insertBST(root->right, node);
    return root;
}

void inorderToHeap(Baggage* root, priority_queue<Baggage*, vector<Baggage*>, CompareUrgency>& minHeap) {
    if (!root) return;
    inorderToHeap(root->left, minHeap);
    minHeap.push(root);
    inorderToHeap(root->right, minHeap);
}

int main() {
    // Dummy Data
    Baggage* root = nullptr;
    root = insertBST(root, new Baggage(101, "Alice", 1, 1, 1)); 
    root = insertBST(root, new Baggage(102, "Bob", 3, 2, 3));   
    root = insertBST(root, new Baggage(103, "Charlie", 2, 1, 2));
    root = insertBST(root, new Baggage(104, "David", 1, 2, 2));
    root = insertBST(root, new Baggage(105, "Eva", 2, 2, 1));

    priority_queue<Baggage*, vector<Baggage*>, CompareUrgency> minHeap;
    inorderToHeap(root, minHeap);

    cout << "\nBaggage Processing Order (Highest Priority First):\n";
    while (!minHeap.empty()) {
        Baggage* b = minHeap.top(); minHeap.pop();
        cout << "ID: " << b->baggageID << ", Name: " << b->passengerName
             << ", Urgency: " << b->urgencyScore << endl;
    }

    return 0;
}
