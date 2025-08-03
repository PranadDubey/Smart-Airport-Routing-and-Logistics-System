#include <iostream>
#include <vector>
#include <string>
#include <queue>
#include <map>

struct Passenger {
    int id;
    std::string name;
    std::string documentStatus; // verified, normal, missing
    std::string riskLevel;      // low, medium, high
};

struct Compare {
    bool operator()(const Passenger& a, const Passenger& b) const {
        std::map<std::string, int> riskRank = {
            {"low", 1}, {"medium", 2}, {"high", 3}
        };
        if (riskRank[a.riskLevel] == riskRank[b.riskLevel])
            return a.id > b.id;
        return riskRank[a.riskLevel] > riskRank[b.riskLevel];
    }
};

bool isFastTrackEligible(const Passenger& p) {
    return (p.documentStatus == "verified" && p.riskLevel == "low");
}

int main() {
    //dummy data
    std::vector<Passenger> allPassengers = {
        {101, "Alice", "verified", "low"},
        {102, "Bob", "normal", "medium"},
        {103, "Charlie", "verified", "medium"},
        {104, "David", "verified", "low"},
        {105, "Eva", "missing", "high"},
        {106, "Frank", "verified", "low"},
        {107, "Grace", "normal", "low"},
        {108, "Helen", "normal", "high"}
    };

    std::priority_queue<Passenger, std::vector<Passenger>, Compare> fastTrack;
    std::priority_queue<Passenger, std::vector<Passenger>, Compare> regular;

    for (const auto& p : allPassengers) {
        if (isFastTrackEligible(p))
            fastTrack.push(p);
        else
            regular.push(p);
    }

    std::cout << "Fast-Track Queue (Lowest Risk First):\n";
    while (!fastTrack.empty()) {
        const auto& p = fastTrack.top();
        std::cout << "ID: " << p.id << ", Name: " << p.name
                  << ", Risk: " << p.riskLevel << ", Docs: " << p.documentStatus << "\n";
        fastTrack.pop();
    }

    std::cout << "\nRegular Queue (Lowest Risk First):\n";
    while (!regular.empty()) {
        const auto& p = regular.top();
        std::cout << "ID: " << p.id << ", Name: " << p.name
                  << ", Risk: " << p.riskLevel << ", Docs: " << p.documentStatus << "\n";
        regular.pop();
    }

    return 0;
}
