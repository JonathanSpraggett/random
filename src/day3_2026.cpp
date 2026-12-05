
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
using namespace std;

    
// stoe grid in a 2d vector then basic idea go by each # then count all squars as its row and cols go up to make a square
// i wonder if it would be faster by eliminating searched squars but i dont see a way to discern between counted and not
int day3_p1() {
        
        filesystem::path root = PROJECT_ROOT_DIR;
        filesystem::path file_path = root / "input" / "day3_sample.txt";
        cout<< file_path << endl;
        
        ifstream file(file_path);

        if (!file.is_open()) {
            cerr << "Error: Could not open the file.\n";
            // return 1;
        }
        string text;
        vector<string> grid;
        int rows = 0, cols = 0;
        while(getline(file, text)){
            cout << text << endl;
            grid.push_back(text);
            ++rows;
        }
        cols = text.size();
        int squares = 0;
        for (size_t row = 0; row < rows; ++row){
            for (size_t col = 0; col < cols; ++col){
                if (grid[row][col] == '#'){
                    // straight lines
                    for (size_t i = 1; row+i < rows && col+i < cols; ++i){
                        if (grid[row+i][col] == '#' && grid[row+i][col+i] == '#' && grid[row][col+i] == '#'){
                            ++squares;
                        }
                        
                    }

                    // rotated
                }
            }
        }



        return squares;
    }

    // stoe grid in a 2d vector then basic idea go by each # then count all squars as its row and cols go up to make a square
// then make an eqn how to count rotated squares my adding j to the cornors when it makes sense
int day3_p2() {
        
        filesystem::path root = PROJECT_ROOT_DIR;
        filesystem::path file_path = root / "input" / "day3.txt";
        cout<< file_path << endl;
        
        ifstream file(file_path);

        if (!file.is_open()) {
            cerr << "Error: Could not open the file.\n";
            // return 1;
        }
        string text;
        vector<string> grid;
        int rows = 0, cols = 0;
        auto start = std::chrono::steady_clock::now();
        while(getline(file, text)){
            cout << text << endl;
            grid.push_back(text);
            ++rows;
        }
        cols = text.size();
        int squares = 0;
        for (int row = 0; row < rows; ++row){
            for (int col = 0; col < cols; ++col){
                if (grid[row][col] == '#'){
                    for (int i = 1; row+i < rows && col+i < cols; ++i){
                        for (int j = 0; row+i+j < rows && col+i-j < cols && col-j >= 0; ++j){
                            // straight lines
                            if (grid[row+j][col+i] == '#' && grid[row+i+j][col+i-j] == '#' && grid[row+i][col-j] == '#'){
                                ++squares;
                            }
                        }

                      
                    }
                }
            }
        }

         auto end = std::chrono::steady_clock::now();

    // 3. Calculate the duration (can use nanoseconds, microseconds, milliseconds, or seconds)
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);

    std::cout << "Execution time: " << duration.count() << " microseconds\n";

        return squares;
    }