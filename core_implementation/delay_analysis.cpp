#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>
#include <string>
using namespace std;

unordered_map<string, vector<int>> airportDelayByMonthDP;

int getAverageDelay(string airport, int month) {
    if (airportDelayByMonthDP.find(airport) == airportDelayByMonthDP.end()) {
        vector<int> monthlyDelays = {10, 12, 15, 8, 20, 25, 30, 18, 22, 16, 14, 19};
        airportDelayByMonthDP[airport] = monthlyDelays;
    }
    return airportDelayByMonthDP[airport][month - 1];
}

void mostDelayProneAirport(int month, vector<string> airports) {
    string worstAirport;
    int maxDelay = -1;
    for (auto& airport : airports) {
        int delay = getAverageDelay(airport, month);
        if (delay > maxDelay) {
            maxDelay = delay;
            worstAirport = airport;
        }
    }
    cout << "Most delay-prone airport in month " << month << ": " << worstAirport
         << " with average delay " << maxDelay << " minutes\n\n";
}

struct Edge {
    string to;
    int delay;
};

unordered_map<string, vector<Edge>> graph;
unordered_map<string, int> memo;

int dfs(string node) {
    if (memo.count(node)) return memo[node];

    int maxDelay = 0;
    for (Edge& edge : graph[node]) {
        maxDelay = max(maxDelay, edge.delay + dfs(edge.to));
    }

    return memo[node] = maxDelay;
}

void longestDelayChain(vector<string>& airports) {
    int maxChain = 0;
    string startAirport;
    for (auto& airport : airports) {
        int delay = dfs(airport);
        if (delay > maxChain) {
            maxChain = delay;
            startAirport = airport;
        }
    }
    cout << "Longest delay chain starts from " << startAirport
         << " with total delay: " << maxChain << " minutes\n";
}

int main() {
    vector<string> airports = {"DEL", "BOM", "BLR", "HYD", "CCU"};

    mostDelayProneAirport(7, airports);  

    graph["DEL"] = { {"BOM", 30}, {"BLR", 20} };
    graph["BOM"] = { {"HYD", 25}, {"CCU", 15} };
    graph["BLR"] = { {"HYD", 10} };
    graph["HYD"] = { {"CCU", 35} };
    graph["CCU"] = {}; 

    longestDelayChain(airports);

    return 0;
}
