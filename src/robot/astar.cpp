
#include <iostream>
#include <vector>
#include <unordered_map>
#include <optional>
#include <cmath>
#include <algorithm>
#include <string>
#include <numeric> // Required for std::accumulate
#include <charconv>
#include <sstream>
#include <fstream>
#include <filesystem>
#include <unordered_set>
#include <climits>
#include <chrono>
#include <queue>
#include <functional> 
#include <random>

using namespace std;
struct TestCase {
    vector<vector<int>> grid;
    pair<int, int> start;
    pair<int, int> goal;
    int expected_cost;
};

class AStar{
    vector<vector<int>> grid;
    // using lets me use it as a type
    using heap_entry = tuple<double, int, int>; // cost, row, col // uses first tuple to sort
    pair<int, int> goal;

    public:

    AStar(const vector<vector<int>>& grid1) 
    : grid(grid1){
    }

    vector<pair<int,int>> search(const pair<int, int>& start, const pair<int, int>& goal1){
        goal = goal1;

        // store discovered nodes, sorted by cost f so we always pick the lowest cost next node. this is why its optimal
        priority_queue<heap_entry, vector<heap_entry>, greater<heap_entry>> min_heap; 

        min_heap.push({h(start.first, start.second), start.first, start.second});

        // stores known cost from the start node to the current node in a 2d grid for each node
        vector<vector<double>> g_score(grid.size(), vector<double>(grid[0].size(), numeric_limits<double>::infinity())); 

        // for the current node we store the node coords of where it came from so we can find the cheapest path back.
        vector<vector<pair<int,int>>> came_from(grid.size(), vector<pair<int,int>>(grid[0].size(), {-1, -1}));

        g_score[start.first][start.second] = 0.0;
        
        // moves up, down, left, right
        const array<int,4> dx{-1, 1, 0, 0};
        const array<int,4> dy{0, 0, -1, 1};

        while(!min_heap.empty()){
            auto [f, row, col] = min_heap.top(); // get best action
            pair<int, int> current{row, col};

            min_heap.pop();
            if (current == goal){
                return reconstruct(came_from, current);
            }
            
            // lazy delation, delete stale nodes in open set if its g score has been updated
            if(f > g_score[row][col] + h(row,col)){
                continue;
            }
            // go through each possible actions
            for(size_t action = 0; action < dx.size(); ++action){
                int new_row = row+dx[action];
                int new_col = col+dy[action];

                //bounds
                if( new_row< 0|| new_row>= grid.size() || new_col< 0|| new_col>= grid[0].size() || grid[new_row][new_col] == 1){
                    continue;
                }
                // calculate new g, the 1.0 could be from the edge cost
                double new_g_score = g_score[row][col] + 1.0;

                // if new g is < old g add to exploration and update paths, only add better paths
                if (new_g_score <  g_score[new_row][new_col]){
                    came_from[new_row][new_col] = current;
                    g_score[new_row][new_col] = new_g_score;
                    double f = new_g_score + h(new_row, new_col);
                    min_heap.push({f, new_row, new_col});
                }

            }


        }
        return {};
    }
    vector<pair<int,int>> reconstruct( const vector<vector<pair<int,int>>>& parent, pair<int,int>& curr){
        vector<pair<int,int>> path;
        while(parent[curr.first][curr.second] != make_pair(-1,-1)){
            path.push_back(curr);
            curr = parent[curr.first][curr.second];
        }
        path.push_back(curr); // add start
        reverse(path.begin(), path.end());
        return path;
    }

    double h( const int& row, const int& col){
        return sqrt((goal.first - row)* (goal.first - row) + (goal.second - col)* (goal.second - col));
    }



};
    // 2 pointers 1 at start and at end and inc thi either not the same or a non alpha
    bool isPalindrome(string s) {
        // convert strign to remove non alphanumeric and make all lower case

        int left = 0, right = s.size() - 1;
        while (left<= right) {
            // find next valid character
            while(left<= right && !isalnum(s[left])){
                ++left;
            }

            while(left<= right && !isalnum(s[right])){
                --right;
            }
            
            if (tolower(s[right]) != tolower(s[left] && isalnum(s[right]))){
                return false;
            }
            ++left;
            --right;

        }
        return true;
    }
int main() {

    vector<TestCase> tests = {
    // Test 1: Open grid
    {
        {
            {0,0,0,0,0},
            {0,0,0,0,0},
            {0,0,0,0,0},
            {0,0,0,0,0},
            {0,0,0,0,0}
        },
        {0,0}, {4,4}, 8
    },

    // Test 2: Obstacles
    {
        {
            {0,0,1,0,0},
            {0,0,1,0,0},
            {0,0,0,0,0},
            {0,0,1,0,0},
            {0,0,1,0,0}
        },
        {0,0}, {0,4}, 8
    },

    // Test 3: Long detour
    {
        {
            {0,0,0,1,0,0,0},
            {0,0,0,1,0,0,0},
            {0,0,0,1,0,0,0},
            {0,0,0,1,0,0,0},
            {0,0,0,0,0,0,0}
        },
        {0,0}, {0,6}, 14
    },

    // Test 4: No possible path
    {
        {
            {0,0,0,0,0},
            {0,0,0,0,0},
            {1,1,1,1,1},
            {0,0,0,0,0},
            {0,0,0,0,0}
        },
        {0,0}, {4,4}, -1
    },

    // Test 5: Start equals goal
    {
        {
            {0,0},
            {0,0}
        },
        {0,0}, {0,0}, 0
    },

    // Test 6: Single row
    {
        {
            {0,0,0,0,0}
        },
        {0,0}, {0,4}, 4
    }
};
    for (int i = 0; i < tests.size(); ++i) {
        const auto& test = tests[i];
        auto astar = AStar(test.grid);
        auto path = astar.search(
            test.start,
            test.goal
        );

        int cost = path.empty() 
                 ? -1 
                 : static_cast<int>(path.size()) -1;

        cout << "Test " << i + 1 << ": "
             << (cost == test.expected_cost ? "PASS" : "FAIL")
             << " | Expected: " << test.expected_cost
             << " | Actual: " << cost << endl;

        for (const auto& [r, c] : path) {
            cout << "(" << r << "," << c << ") ";
        }

        cout << endl;
    }
return 0;
}