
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
#include <cassert>
#include <utility> // for std::swap
#include <thread>
#include <mutex>
#include <bitset>

using namespace std;
    // 100 possible perfect squares ie actions. limit by n , each step is the number of ints in sum
    // bfs with a set for prev combo and we add every possible action with everything in set and make a set every layer so we have the possible
    // Nodes are the accumulated sums, edges are the addition of a perfect square, and depth is the number of squares used.
    int numSquares(int n) {
        // create action list and inital set and inital que
        vector<int> actions;
        unordered_set<int> prev_combo;
        queue<int> que;
        for(int i = 1; i*i <= n; ++i){
            actions.push_back(i*i);
            prev_combo.insert(i*i);
            que.push(i*i);
        }

        
        int steps = 0;
        while(!que.empty()){
            int layer_size = que.size();
            // go through layer
            for(int i = 0; i< layer_size; ++i){
                int curr = que.front();
                que.pop();

                // check goal
                if(curr == n) return steps+1;
                // find next nodes
                for( const auto& ps: actions){
                    int new_node = ps+curr;
                    if(new_node <= n && prev_combo.count(new_node) == 0){ // has it been visited // removes dupes
                        que.push(new_node);
                        prev_combo.insert(new_node);
                    }
                }
            }
            ++steps;
            


        }
        return steps;



        
    }
    // have a vector for the stack and a stack for the min elements and when we push if the val is less or equal we push on the stack and when we pop it we pop minstack
    class MinStack {
        vector<int> data;
        vector<int> min_stack;

    public:
        MinStack() {
            
        }
        
        void push(int value) {
                // check if min stack is empty or the val is less or equal to the min element
                if(min_stack.empty() || value <= min_stack.back()){
                    min_stack.push_back(value);
                }
                data.push_back(value);
        }
        
        void pop() {
            if(data.back() == min_stack.back()){
                min_stack.pop_back();
            }
            data.pop_back();
            
        }
        
        int top() {
            return data.back();
        }
        
        int getMin() {
            return min_stack.back();
            
        }
    };
    // use a stack to get the first ( and if the next parenthis is not the same type then or stack not empty return false
    // could use a hashtable to make the 
    bool isValid(string s) {
        vector<char> stack; // tracks open parenthis
        unordered_map<char,char> hash; // maps close to open
        hash[')'] ='('; 
        hash[']'] ='['; 
        hash['}'] ='{'; 
        // go through the strign char by char
        for(const auto& ch: s){
            // is it the end of a parenthis
            if (ch == ')' || ch == ']' ||ch == '}'){
                // invalid if nothing before hand or the opens dont match
                if(stack.empty() || hash[ch] != stack.back()) return false; 
                stack.pop_back();
               
            }
            else{
                stack.push_back(ch); // add open to stack
            }
       

        }
        return stack.empty();
        
    }
    void dfs_recursive(int row, int col,const array<int,4> &dr,const array<int,4> &dc,   vector<vector<char>>& grid){

        // check next nodes
        for(size_t i = 0; i < 4; ++i){
            // calc new node
            int new_row = row + dr[i];
            int new_col = col + dc[i];
            // check bounds
            if (new_row < 0 || new_col < 0 || new_row >= grid.size() || new_col >= grid[0].size() ) continue;

            if(grid[new_row][new_col] == '1'){
                grid[new_row][new_col] = '0'; // mark as visited
                dfs_recursive(new_row, new_col,dr, dc, grid); // call child
            }

        }


    }

    //dfs iterate through matrix if island start dfs and set the grid/ visited to 0/ visited to make sure we dont go to the same island
    // when the stack is empty inc the island as its been fully explored
    int numIslands(vector<vector<char>>& grid) {

        // up, down, left, right
        constexpr array<int, 4> dr {-1,1,0,0};
        constexpr array<int, 4> dc {-0,0,-1,1};
        int count = 0;

        for( size_t row = 0; row < grid.size(); ++row){
            for( size_t col = 0; col < grid[0].size(); ++col){
                    if(grid[row][col] == '1'){
                        grid[row][col] = '0'; // mark as visited
                        dfs_recursive(row, col,dr, dc, grid); // call child
                        ++count;
                    }
            }
        }

        return count;
        
    }
class Node {
public:
    int val;
    vector<Node*> neighbors;
    Node() {
        val = 0;
        neighbors = vector<Node*>();
    }
    Node(int _val) {
        val = _val;
        neighbors = vector<Node*>();
    }
    Node(int _val, vector<Node*> _neighbors) {
        val = _val;
        neighbors = _neighbors;
    }
};
    // todo could redo with bfs
    void dfs_rec(Node* copy_node, Node* node, unordered_map<int, Node*> &hash){
        copy_node->neighbors.reserve(node->neighbors.size());
        // go through neighbors
        for (const auto& i: node->neighbors){
            auto [it, insert] = hash.try_emplace(i->val, nullptr); // try insert

            if(insert) {
                it->second = new Node(i->val); // create new node
                copy_node->neighbors.push_back(it->second); // store new node in neighbors vector
                dfs_rec(it->second, i, hash); // call child

            }
            else{ // if in hash
                copy_node->neighbors.push_back(it->second); // store node in neighbors vector
            }
        }

    }
    // start at inital node use dfs to go through its neighbor, when it doesnt exist in hashtable create it other wise append the ptr to nide neigbors
    Node* cloneGraph(Node* node) {
        if (node == nullptr) return nullptr; // edge case when empty 
        unordered_map<int, Node*> hash; // need to prevent infinite cycles
        Node* copy_node = new Node(node->val);
        hash[1] = copy_node;
        dfs_rec(copy_node, node, hash);
        return copy_node;
    }

    struct TreeNode {
      int val;
      TreeNode *left;
      TreeNode *right;
      TreeNode() : val(0), left(nullptr), right(nullptr) {}
      TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
      TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
    };
    void dfs_tree(TreeNode* root, vector<int> &result) {
        if (root == nullptr) return;

        dfs_tree(root->left, result);
        result.push_back(root->val);
        dfs_tree(root->right, result);


    }
    // left, root, right
    vector<int> inorder2Traversal(TreeNode* root) {
        vector<int> result;
        dfs_tree(root, result);
        return result;
    }


    // left, root, right
    vector<int> inorderTraversal(TreeNode* root) {
        if (root == nullptr) return {};
        vector<int> result;
        TreeNode* curr = root;
        vector<TreeNode*> stack; // future nodes to explore
        // only progress curr when at end
        while(curr != nullptr || !stack.empty()){ // keep going until hit a dead end
            // explore left side
            while(curr!=nullptr){
                stack.push_back(curr); // add to stack
                curr = curr->left; // go to next left node until end
            }

            curr = stack.back(); // restore node to most left node
            stack.pop_back(); // pop from stack
            result.push_back(curr->val);
            curr = curr->right; // go to right side


        }
        return result;
    }

int main() {
    // vector<vector<char>> grid = {{'1', '1', '1', '1', '0'}, {'1', '1', '0', '1', '0'}, {'1', '1', '0', '0', '0'}, {'0', '0', '0', '0', '0'}};
    // int ans = numIslands(grid);
    // cout << "  " << boolalpha <<ans << endl;
    // vector<vector<int>> rooms = {{2147483647, -1, 0, 2147483647}, {2147483647, 2147483647, 2147483647, -1}, {2147483647, -1, 2147483647, -1}, {0, -1, 2147483647, 2147483647}};
    // wallsAndGates(rooms);
    // ListNode a{1};

    // ListNode aa{2 };
    
    // auto* ans = mergeTwoLists(&a,&aa);
    // string s = "A man, a plan, a canal: Panama";
    // bool ans = isPalindrome(s);

    // cout << "reuslt\n"  << boolalpha<< ans <<endl;





    // vector<int> nums = {1, 1, 1, 2, 2, 3};
    // int k = 2;
    TreeNode c{3};
    TreeNode b{2,&c, nullptr};
    TreeNode a{1, nullptr, &b};
    // vector<int>  ans = inorderTraversal(&a);
    vector<int>  ans = inorderTraversal(nullptr);



    cout << "reuslt\n" <<endl;

    for (const auto& i : ans){

        cout << i << "\n";
    }


    // vector<int> nums = {1, 0, -1, 0, -2, 2};
    // int target = 0;
    // vector<vector<int>>  ans = fourSum(nums, target);
    // cout << "reuslt\n" <<endl;

    // for (const auto& i : ans){
    //     for (const auto& j : i){
    //         cout << j << "  ";
    //     }
    //     cout <<"\n";
    // }




    return 0;
}
