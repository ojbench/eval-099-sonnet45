#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

class Solution {
private:
    int m, n;
    vector<vector<int>> grid;
    vector<vector<bool>> visited;

    // DFS to explore all connected water cells and sum up the fish
    int dfs(int row, int col) {
        // Check boundaries
        if (row < 0 || row >= m || col < 0 || col >= n) {
            return 0;
        }

        // Check if it's land (0) or already visited
        if (grid[row][col] == 0 || visited[row][col]) {
            return 0;
        }

        // Mark as visited
        visited[row][col] = true;

        // Collect fish from current cell
        int fishCount = grid[row][col];

        // Explore all 4 adjacent cells (up, down, left, right)
        fishCount += dfs(row - 1, col);  // up
        fishCount += dfs(row + 1, col);  // down
        fishCount += dfs(row, col - 1);  // left
        fishCount += dfs(row, col + 1);  // right

        return fishCount;
    }

public:
    int maxFish() {
        int maxCatch = 0;

        // Try starting from each water cell
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                // If it's a water cell and not visited
                if (grid[i][j] > 0 && !visited[i][j]) {
                    // Calculate total fish in this connected region
                    int currentCatch = dfs(i, j);
                    maxCatch = max(maxCatch, currentCatch);
                }
            }
        }

        return maxCatch;
    }

    void readInput() {
        cin >> m >> n;
        grid.resize(m, vector<int>(n));
        visited.resize(m, vector<bool>(n, false));

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                cin >> grid[i][j];
            }
        }
    }
};

int main() {
    Solution solution;
    solution.readInput();
    cout << solution.maxFish() << endl;
    return 0;
}
