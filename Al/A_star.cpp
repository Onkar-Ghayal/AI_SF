#include <iostream>
#include <vector>
#include <queue>
#include <cmath>

using namespace std;

// Structure for each node
struct Node {
    int x, y;
    int g, h, f;

    // Priority Queue comparison
    bool operator<(const Node& other) const {
        return f > other.f;
    }
};

// Heuristic Function (Manhattan Distance)
int heuristic(int x1, int y1, int x2, int y2) {
    return abs(x1 - x2) + abs(y1 - y2);
}

// Check valid position
bool isValid(int x, int y, int rows, int cols,
             vector<vector<int>>& grid,
             vector<vector<bool>>& visited) {

    return (x >= 0 && y >= 0 &&
            x < rows && y < cols &&
            grid[x][y] == 0 &&
            !visited[x][y]);
}

// A* Algorithm
void astar(vector<vector<int>>& grid,
           int rows, int cols,
           pair<int,int> start,
           pair<int,int> goal) {

    priority_queue<Node> pq;

    vector<vector<bool>> visited(rows,
                                 vector<bool>(cols, false));

    // Start node
    Node startNode;

    startNode.x = start.first;
    startNode.y = start.second;

    startNode.g = 0;

    startNode.h = heuristic(start.first,
                            start.second,
                            goal.first,
                            goal.second);

    startNode.f = startNode.g + startNode.h;

    pq.push(startNode);

    // Directions: up, down, left, right
    int dx[] = {-1, 1, 0, 0};
    int dy[] = {0, 0, -1, 1};

    while (!pq.empty()) {

        Node current = pq.top();
        pq.pop();

        int x = current.x;
        int y = current.y;

        // Goal reached
        if (x == goal.first && y == goal.second) {
            cout << "\nGoal Reached!" << endl;
            cout << "Shortest Cost = "
                 << current.f << endl;
            return;
        }

        visited[x][y] = true;

        // Explore neighbors
        for (int i = 0; i < 4; i++) {

            int newX = x + dx[i];
            int newY = y + dy[i];

            if (isValid(newX, newY,
                        rows, cols,
                        grid, visited)) {

                Node neighbor;

                neighbor.x = newX;
                neighbor.y = newY;

                neighbor.g = current.g + 1;

                neighbor.h = heuristic(newX,
                                       newY,
                                       goal.first,
                                       goal.second);

                neighbor.f = neighbor.g + neighbor.h;

                pq.push(neighbor);
            }
        }
    }

    cout << "\nPath Not Found!" << endl;
}

// Main Function
int main() {

    int rows, cols;

    cout << "Enter rows: ";
    cin >> rows;

    cout << "Enter columns: ";
    cin >> cols;

    vector<vector<int>> grid(rows,
                             vector<int>(cols));

    cout << "\nEnter Grid (0 = path, 1 = obstacle):\n";

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            cin >> grid[i][j];
        }
    }

    int sx, sy, gx, gy;

    cout << "\nEnter Start Position (x y): ";
    cin >> sx >> sy;

    cout << "Enter Goal Position (x y): ";
    cin >> gx >> gy;

    astar(grid,
          rows,
          cols,
          {sx, sy},
          {gx, gy});

    return 0;
}