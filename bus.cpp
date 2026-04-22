#include <bits/stdc++.h>
using namespace std;

class BusSystem {
    unordered_map<string, vector<pair<string, pair<int, int>>>> graph;
    // {neighbor, {distance, fare}}

public:

    void addRoute(string u, string v, int dist, int fare) {
        graph[u].push_back({v, {dist, fare}});
        graph[v].push_back({u, {dist, fare}});
    }

    void display() {
        cout << "\nBus Network:\n";
        for (auto &node : graph) {
            cout << node.first << " -> ";
            for (auto &nbr : node.second) {
                cout << "(" << nbr.first 
                     << ", Dist:" << nbr.second.first 
                     << ", Fare:" << nbr.second.second << ") ";
            }
            cout << endl;
        }
    }

    void shortestPath(string start, string end) {

        unordered_map<string, int> dist;
        unordered_map<string, int> fare;
        unordered_map<string, string> parent;

        for (auto &node : graph) {
            dist[node.first] = INT_MAX;
            fare[node.first] = INT_MAX;
        }

        priority_queue<pair<int, string>, vector<pair<int, string>>, greater<>> pq;

        dist[start] = 0;
        fare[start] = 0;
        pq.push({0, start});

        while (!pq.empty()) {
            auto curr = pq.top();
            pq.pop();

            string u = curr.second;

            for (auto &nbr : graph[u]) {
                string v = nbr.first;
                int d = nbr.second.first;
                int f = nbr.second.second;

                if (dist[v] > dist[u] + d) {
                    dist[v] = dist[u] + d;
                    fare[v] = fare[u] + f;
                    parent[v] = u;
                    pq.push({dist[v], v});
                }
            }
        }

        if (dist[end] == INT_MAX) {
            cout << "No route found!\n";
            return;
        }

        cout << "\nShortest Distance: " << dist[end] << " km\n";
        cout << "Total Fare: Rs." << fare[end]<< endl;
        vector<string> path;
        string curr = end;

        while (curr != start) {
            path.push_back(curr);
            curr = parent[curr];
        }
        path.push_back(start);

        reverse(path.begin(), path.end());

        cout << "Route: ";
        for (auto &p : path) {
            cout << p;
            if (p != end) cout << " -> ";
        }
        cout << endl;
    }
};

int main() {
    BusSystem system;

    // Predefined real routes


    system.addRoute("Thane", "Mulund", 8, 15);
    system.addRoute("Mulund", "Ghatkopar", 10, 20);
    system.addRoute("Ghatkopar", "Kurla", 5, 10);
    system.addRoute("Kurla", "Sion", 4, 8);
     system.addRoute("Sion", "Dadar", 6, 12);
    system.addRoute("Dadar", "MumbaiCentral", 5, 10);

// Eastern side
    system.addRoute("Thane", "Bhiwandi", 12, 25);
    system.addRoute("Bhiwandi", "Kalyan", 10, 20);
    system.addRoute("Kalyan", "Dombivli", 6, 10);
system.addRoute("Dombivli", "Thane", 15, 30);

// Cross connections (important for optimization)
system.addRoute("Ghatkopar", "Dadar", 12, 25);
system.addRoute("Mulund", "Thane", 8, 15);
system.addRoute("Kalyan", "Thane", 18, 35);

// Extra routes for multiple path options
system.addRoute("Kurla", "Bhiwandi", 20, 40);
system.addRoute("Dombivli", "Ghatkopar", 18, 30);
system.addRoute("Sion", "Ghatkopar", 7, 12);

    int choice;

    while (true) {
        cout << "\n===== Bus Route Optimization System =====\n";
        cout << "1. Display Network\n";
        cout << "2. Find Shortest Route\n";
        cout << "3. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            system.display();

        } else if (choice == 2) {
            string start, end;
            cout << "Enter starting stop: ";
            cin >> start;
            cout << "Enter destination stop: ";
            cin >> end;

            system.shortestPath(start, end);

        } else if (choice == 3) {
            cout << "Exiting...\n";
            break;

        } else {
            cout << "Invalid choice!\n";
        }
    }

    return 0;
}