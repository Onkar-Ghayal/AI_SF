/**
 * Application: Social Media
 * 1. BFS - Friend Levels (Friend, Friend of Friend)
 * 2. DFS - Find path between two users
 */

#include <iostream>
#include <vector>
#include <queue>
#include <unordered_map>
using namespace std;

unordered_map<int, vector<int>> graph;
unordered_map<int, bool> visited;
vector<int> path;

// ─────────────────────────────────────
// BFS - Friend Levels
// ─────────────────────────────────────
void bfs(int startuser) {
    queue<int> q;
    unordered_map<int, int> level;

    q.push(startuser);
    level[startuser] = 0;

    while (!q.empty()) {
        int first = q.front();
        q.pop();

        if (level[first] == 2)
            continue;

        for (int user : graph[first]) {
            if (level.find(user) == level.end()) {
                level[user] = level[first] + 1;
                q.push(user);
            }
        }
    }

    cout << "\nConnections of User " << startuser << ":\n";
    for (auto a : level) {
        cout << "User " << a.first << " = ";
        if (a.second == 0)      cout << "Own Profile\n";
        else if (a.second == 1) cout << "Friend\n";
        else if (a.second == 2) cout << "Friend of Friend\n";
    }
}

// ─────────────────────────────────────
// DFS - Find Path Between Users
// ─────────────────────────────────────
bool ispresent(int current, int target) {
    visited[current] = true;
    path.push_back(current);

    if (current == target)
        return true;

    for (int nextUser : graph[current]) {
        if (!visited[nextUser]) {
            if (ispresent(nextUser, target))
                return true;
        }
    }

    path.pop_back();
    return false;
}

// ─────────────────────────────────────
// MAIN
// ─────────────────────────────────────
int main() {
    int n, m;
    cout << "Enter number of users: ";
    cin >> n;
    cout << "Enter number of connections: ";
    cin >> m;

    cout << "Enter connections (u v):\n";
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        graph[u].push_back(v);
        graph[v].push_back(u);
    }

    int choice;
    bool run = true;

    while (run) {
        cout << "\n===== Social Media App =====\n";
        cout << "1. Show Friend Levels (BFS)\n";
        cout << "2. Find Connection Between Users (DFS)\n";
        cout << "3. Exit\n";
        cout << "Choice: ";
        cin >> choice;

        switch (choice) {
            case 1: {
                int user;
                cout << "Enter user: ";
                cin >> user;
                bfs(user);
                break;
            }
            case 2: {
                int startnode, endnode;
                cout << "Enter start user: ";
                cin >> startnode;
                cout << "Enter end user: ";
                cin >> endnode;

                visited.clear();
                path.clear();

                if (ispresent(startnode, endnode)) {
                    cout << "Connection found!\n";
                    cout << "Path: ";
                    for (int i = 0; i < path.size(); i++) {
                        cout << path[i];
                        if (i != path.size() - 1) cout << " -> ";
                    }
                    cout << endl;
                } else {
                    cout << "No connection between " << startnode << " and " << endnode << endl;
                }
                break;
            }
            case 3:
                cout << "Exiting...\n";
                run = false;
                break;

            default:
                cout << "Invalid choice!\n";
        }
    }

    return 0;
}