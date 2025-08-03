#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <unordered_map>
#include <queue>
#include <cmath>
#include <limits>
#include <set>

using namespace std;

const double EARTH_RADIUS_KM = 6371.0;

struct Airport {
    string iata;
    string name;
    string city;
    string country;
    double latitude;
    double longitude;
};

struct Edge {
    string to;
    double distance;
};

unordered_map<string, Airport> airportMap;
unordered_map<string, vector<Edge>> graph;

double toRadians(double degree) {
    return degree * M_PI / 180.0;
}

double haversine(double lat1, double lon1, double lat2, double lon2) {
    double dLat = toRadians(lat2 - lat1);
    double dLon = toRadians(lon2 - lon1);
    lat1 = toRadians(lat1);
    lat2 = toRadians(lat2);

    double a = sin(dLat / 2) * sin(dLat / 2) +
               cos(lat1) * cos(lat2) * sin(dLon / 2) * sin(dLon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    return EARTH_RADIUS_KM * c;
}

void loadAirports(const string& filename) {
    ifstream file(filename);
    string line;

    getline(file, line);

    while (getline(file, line)) {
        stringstream ss(line);
        string iata, name, city, country, latStr, lonStr;

        getline(ss, iata, ',');
        getline(ss, name, ',');
        getline(ss, city, ',');
        getline(ss, country, ',');
        getline(ss, latStr, ',');
        getline(ss, lonStr, ',');

        if (iata.empty()) continue;

        Airport ap;
        ap.iata = iata;
        ap.name = name;
        ap.city = city;
        ap.country = country;
        try {
            ap.latitude = stod(latStr);
            ap.longitude = stod(lonStr);
        } catch (...) {
            continue; 
        }

        airportMap[iata] = ap;
    }
}

void loadRoutes(const string& filename) {
    ifstream file(filename);
    string line;

    getline(file, line); 

    while (getline(file, line)) {
        stringstream ss(line);
        string airline, source, destination;

        getline(ss, airline, ',');
        getline(ss, source, ',');
        getline(ss, destination, ',');

        if (airportMap.count(source) && airportMap.count(destination)) {
            const Airport& src = airportMap[source];
            const Airport& dst = airportMap[destination];
            double dist = haversine(src.latitude, src.longitude, dst.latitude, dst.longitude);
            graph[source].push_back({ destination, dist });
        }
    }
}

void dijkstra(const string& start, const string& end) {
    unordered_map<string, double> dist;
    unordered_map<string, bool> visited;

    for (const auto& pair : airportMap) {
        dist[pair.first] = numeric_limits<double>::infinity();
        visited[pair.first] = false;
    }

    dist[start] = 0.0;
    using P = pair<double, string>; 
    priority_queue<P, vector<P>, greater<P>> pq;
    pq.push(make_pair(0.0, start));

    while (!pq.empty()) {
        P top = pq.top(); pq.pop();
        double currentDist = top.first;
        string u = top.second;

        if (visited[u]) continue;
        visited[u] = true;

        for (const Edge& edge : graph[u]) {
            double newDist = currentDist + edge.distance;
            if (newDist < dist[edge.to]) {
                dist[edge.to] = newDist;
                pq.push(make_pair(newDist, edge.to));
            }
        }
    }

    if (dist[end] == numeric_limits<double>::infinity()) {
        cout << "No path found from " << start << " to " << end << ".\n";
    } else {
        cout << "Shortest distance from " << start << " to " << end << " is " << dist[end] << " km\n";
    }
}

int main() {
    loadAirports("../clean_data/clean_airports.csv");
    loadRoutes("../clean_data/clean_routes.csv");

    string start, end;
    cout << "Enter source airport IATA code: ";
    cin >> start;
    cout << "Enter destination airport IATA code: ";
    cin >> end;

    if (airportMap.count(start) == 0 || airportMap.count(end) == 0) {
        cout << "Invalid source or destination airport code.\n";
        return 1;
    }

    dijkstra(start, end);
    return 0;
}
