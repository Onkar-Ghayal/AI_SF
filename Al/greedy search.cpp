#include <iostream>
#include <vector>
using namespace std;

void selectionSort(vector<string>& name, vector<double>& price) {
    int n = price.size();

    for (int i = 0; i < n - 1; i++) {

        int minIndex = i;

        for (int j = i + 1; j < n; j++) {
            if (price[j] < price[minIndex]) {
                minIndex = j;
            }
        }

        // swap both name and price
        swap(price[i], price[minIndex]);
        swap(name[i], name[minIndex]);

        // print step
        cout << "Step " << i + 1 << ": ";
        for (int k = 0; k < n; k++) {
            cout << name[k] << "(" << price[k] << ") ";
        }
        cout << "\n";
    }
}

int main() {
    int n;
    cout << "Enter number of products: ";
    cin >> n;

    vector<string> name(n);
    vector<double> price(n);

    cout << "Enter product name and price:\n";
    for (int i = 0; i < n; i++) {
        cin >> name[i] >> price[i];
    }

    cout << "\nBefore Sorting:\n";
    for (int i = 0; i < n; i++) {
        cout << name[i] << " -> Rs." << price[i] << "\n";
    }

    cout << "\nSorting Steps:\n";
    selectionSort(name, price);

    cout << "\nAfter Sorting (Low to High Price):\n";
    for (int i = 0; i < n; i++) {
        cout << i + 1 << ". " << name[i] << " -> Rs." << price[i] << "\n";
    }

    return 0;
}




#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// sort by profit (descending)
bool compare(pair<string, pair<int,int>> a, pair<string, pair<int,int>> b) {
    return a.second.second > b.second.second;
}

void jobScheduling(vector<pair<string, pair<int,int>>>& jobs) {

    int n = jobs.size();

    // sort by profit
    sort(jobs.begin(), jobs.end(), compare);

    // find max deadline
    int maxDeadline = 0;
    for (int i = 0; i < n; i++) {
        if (jobs[i].second.first > maxDeadline)
            maxDeadline = jobs[i].second.first;
    }

    vector<string> slot(maxDeadline + 1, "Empty");
    vector<bool> filled(maxDeadline + 1, false);

    int totalProfit = 0;

    // scheduling
    for (int i = 0; i < n; i++) {

        int deadline = jobs[i].second.first;
        int profit   = jobs[i].second.second;
        string name  = jobs[i].first;

        for (int j = deadline; j >= 1; j--) {
            if (!filled[j]) {
                slot[j] = name;
                filled[j] = true;
                totalProfit += profit;
                break;
            }
        }
    }

    // output
    cout << "\nScheduled Jobs:\n";
    for (int i = 1; i <= maxDeadline; i++) {
        if (filled[i])
            cout << "Slot " << i << " -> " << slot[i] << "\n";
    }

    cout << "Total Profit: " << totalProfit << "\n";
}

int main() {

    int n;
    cout << "Enter number of jobs: ";
    cin >> n;

    vector<pair<string, pair<int,int>>> jobs(n);

    cout << "Enter name deadline profit:\n";
    for (int i = 0; i < n; i++) {
        cin >> jobs[i].first >> jobs[i].second.first >> jobs[i].second.second;
    }

    jobScheduling(jobs);

    return 0;
}




/**
 * Problem Statement: Implement Greedy Search Algorithm
 * Algorithm: Dijkstra's Shortest Path
 * Application: City Navigation System
 */

#include <iostream>
#include <vector>
#include <queue>
#include <string>
using namespace std;

int V;
vector<string> cities;

int getIndex(string name) {
    for (int i = 0; i < V; i++)
        if (cities[i] == name) return i;
    return -1;
}

vector<int> dijkstra(vector<vector<pair<int,int>>>& adj, int src) {

    vector<int> dist(V, 1e9);
    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;

    dist[src] = 0;
    pq.push({0, src});

    while (!pq.empty()) {
        int d    = pq.top().first;
        int node = pq.top().second;
        pq.pop();

        if (d > dist[node]) continue;

        for (auto it : adj[node]) {
            int next = it.first;
            int wt   = it.second;

            if (dist[node] + wt < dist[next]) {
                dist[next] = dist[node] + wt;
                pq.push({dist[next], next});
            }
        }
    }
    return dist;
}

int main() {
    cout << "=== City Navigation System (Dijkstra's) ===\n\n";

    int E;
    cout << "Enter number of cities: ";
    cin >> V;

    cities.resize(V);
    cout << "Enter city names:\n";
    for (int i = 0; i < V; i++) {
        cout << "  City " << i + 1 << ": ";
        cin >> cities[i];
    }

    cout << "\nEnter number of roads: ";
    cin >> E;

    vector<vector<pair<int,int>>> adj(V);
    cout << "Enter roads (city1 city2 distance):\n";
    for (int i = 0; i < E; i++) {
        string u, v; int w;
        cout << "  Road " << i + 1 << ": ";
        cin >> u >> v >> w;
        int uid = getIndex(u);
        int vid = getIndex(v);
        if (uid == -1 || vid == -1) { cout << "Unknown city!\n"; i--; continue; }
        adj[uid].push_back({vid, w});
        adj[vid].push_back({uid, w});
    }

    string src;
    cout << "\nEnter source city: ";
    cin >> src;
    int srcId = getIndex(src);
    if (srcId == -1) { cout << "Unknown city!\n"; return 0; }

    vector<int> dist = dijkstra(adj, srcId);

    cout << "\nShortest Distance from " << src << ":\n";
    for (int i = 0; i < V; i++) {
        if (i == srcId) continue;
        cout << "  " << src << " --> " << cities[i] << " = ";
        if (dist[i] == 1e9) cout << "No path\n";
        else cout << dist[i] << " km\n";
    }

    return 0;
}


/**
 * Problem Statement: Implement Greedy Search Algorithm
 * Algorithm: Prim's Minimum Spanning Tree
 * Application: Connect Cities with Minimum Road Cost
 */
#include <iostream>
#include <vector>
#include <queue>
#include <string>
using namespace std;

int V;
vector<string> cities;

// Convert city name → index
int getIndex(string name) {
    for (int i = 0; i < V; i++)
        if (cities[i] == name) return i;
    return -1;
}

// Prim's MST with path
int spanningTree(vector<vector<pair<int,int>>>& adj) {

    // {weight, node}
    priority_queue<pair<int,int>,
        vector<pair<int,int>>,
        greater<pair<int,int>>> pq;

    vector<int> vis(V, 0);
    vector<int> parent(V, -1);

    pq.push({0, 0}); // start from node 0
    int sum = 0;

    cout << "\nSelected Roads (MST Path):\n";

    while (!pq.empty()) {
        int wt = pq.top().first;
        int node = pq.top().second;
        pq.pop();

        if (vis[node]) continue;

        vis[node] = 1;
        sum += wt;

        // print edge
        if (parent[node] != -1) {
            cout << cities[parent[node]] << " → "
                 << cities[node] << " (cost = " << wt << " km)\n";
        }

        for (auto it : adj[node]) {
            int adjNode = it.first;
            int edW = it.second;

            if (!vis[adjNode]) {
                pq.push({edW, adjNode});

                // update parent only if not visited yet
                parent[adjNode] = node;
            }
        }
    }

    return sum;
}

int main() {

    cout << "=== Connect Cities Min Cost (Prim's MST with Path) ===\n\n";

    int E;
    cout << "Enter number of cities: ";
    cin >> V;

    cities.resize(V);

    cout << "Enter city names:\n";
    for (int i = 0; i < V; i++) {
        cout << "  City " << i + 1 << ": ";
        cin >> cities[i];
    }

    cout << "\nEnter number of roads: ";
    cin >> E;

    // adjacency list (pair style)
    vector<vector<pair<int,int>>> adj(V);

    cout << "Enter roads (city1 city2 distance):\n";
    for (int i = 0; i < E; i++) {
        string u, v;
        int w;

        cout << "  Road " << i + 1 << ": ";
        cin >> u >> v >> w;

        int uid = getIndex(u);
        int vid = getIndex(v);

        if (uid == -1 || vid == -1) {
            cout << "Unknown city!\n";
            i--;
            continue;
        }

        // undirected graph
        adj[uid].push_back({vid, w});
        adj[vid].push_back({uid, w});
    }

    int totalCost = spanningTree(adj);

    cout << "\nTotal Minimum Road Cost: " << totalCost << " km\n";

    return 0;
}