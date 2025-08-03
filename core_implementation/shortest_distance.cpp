
#include <iostream>
#include <fstream>
#include <sstream>
#include <unordered_map>
#include <vector>
#include <queue>
#include <cmath>
#include <climits>
#include <algorithm>

using namespace std;

struct Airport {
    string name, city, country;
    double lat, lon;
};

unordered_map<string, Airport> airports;
unordered_map<string, vector<pair<string, double>>> graph;

const double EARTH_RADIUS = 6371.0;

double toRadians(double degree) {
    return degree * M_PI / 180.0;
}

double haversine(double lat1, double lon1, double lat2, double lon2) {
    lat1 = toRadians(lat1); lon1 = toRadians(lon1);
    lat2 = toRadians(lat2); lon2 = toRadians(lon2);
    double dlat = lat2 - lat1, dlon = lon2 - lon1;
    double a = pow(sin(dlat / 2), 2) + cos(lat1) * cos(lat2) * pow(sin(dlon / 2), 2);
    return 2 * EARTH_RADIUS * asin(sqrt(a));
}

void loadAirports(const string& filename) {
    ifstream file(filename);
    string line;
    getline(file, line); 
    while (getline(file, line)) {
        stringstream ss(line);
        string code, name, city, country, latStr, lonStr;
        getline(ss, code, ',');
        getline(ss, name, ',');
        getline(ss, city, ',');
        getline(ss, country, ',');
        getline(ss, latStr, ',');
        getline(ss, lonStr, ',');

        try {
            Airport a = {name, city, country, stod(latStr), stod(lonStr)};
            airports[code] = a;
        } catch (...) {
            continue;
        }
    }
}

void loadRoutes(const string& filename) {
    ifstream file(filename);
    string line;
    getline(file, line); 
    while (getline(file, line)) {
        stringstream ss(line);
        string airline, src, dest;
        getline(ss, airline, ',');
        getline(ss, src, ',');
        getline(ss, dest, ',');

        if (airports.find(src) != airports.end() && airports.find(dest) != airports.end()) {
            double dist = haversine(
                airports[src].lat, airports[src].lon,
                airports[dest].lat, airports[dest].lon
            );
            graph[src].push_back({dest, dist});
        }
    }
}

void dijkstra(const string& start, const string& end) {
    unordered_map<string, double> dist;
    unordered_map<string, string> prev;
    for (auto& a : airports) dist[a.first] = INT_MAX;
    dist[start] = 0;

    priority_queue<pair<double, string>, vector<pair<double, string>>, greater<>> pq;
    pq.push({0, start});

    while (!pq.empty()) {
        pair<double, string> top = pq.top(); pq.pop();
        double d = top.first;
        string u = top.second;

        if (u == end) break;
        if (d > dist[u]) continue;

        for (size_t i = 0; i < graph[u].size(); ++i) {
            string v = graph[u][i].first;
            double w = graph[u][i].second;
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                prev[v] = u;
                pq.push({dist[v], v});
            }
        }
    }

    if (dist[end] == INT_MAX) {
        cout << "No path found.\n";
        return;
    }

    vector<string> path;
    for (string at = end; !at.empty(); at = prev[at])
        path.push_back(at);
    reverse(path.begin(), path.end());

    cout << "Shortest distance from " << start << " to " << end << ": " << dist[end] << " km\n";
    cout << "Path: ";
    for (string code : path)
        cout << code << " ";
    cout << endl;
}

int main() {
    loadAirports("../clean_data/clean_airports.csv");
    loadRoutes("../clean_data/clean_routes.csv");

    string src, dest;
    cout << "Enter source airport IATA code: ";
    cin >> src;
    cout << "Enter destination airport IATA code: ";
    cin >> dest;

    if (airports.find(src) == airports.end() || airports.find(dest) == airports.end()) {
        cout << "Invalid airport code.\n";
        return 1;
    }

    cout << "\n--- Dijkstra ---\n";
    dijkstra(src, dest);

    return 0;
}
