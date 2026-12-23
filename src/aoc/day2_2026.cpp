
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

using namespace std;
// first idea is a 2d array to map all possible outcomes adn then iterate the string and add distance
    int day2_p1() {
        
        filesystem::path root = PROJECT_ROOT_DIR;
        filesystem::path file_path = root / "input" / "day2_sample.txt";
        cout<< file_path << endl;
        
        ifstream file(file_path);

        if (!file.is_open()) {
            cerr << "Error: Could not open the file.\n";
            // return 1;
        }
        string text;
        while(getline(file, text)){
            cout << text << endl;
        }
        int distance = 0;
        int current = 0;
        unordered_map<char,int> dict;
        dict['r'] = 0;
        dict['o'] = 1;
        dict['y'] = 2;
        dict['g'] = 3;
        dict['b'] = 4;
        dict['v'] = 5;

        // could encode the string to a numeric value through a hash or hadrcode if its small
        for(const auto& i: text){
            int next = dict[i];
            int next_distance;

            if(current == next){
                next_distance = 6;

            }
            else if(current > next){
                next_distance = (next +6 - current) % 6;

            }
            else{
                next_distance = (next - current) % 6;
            }
            current = next;
            distance += next_distance;
        }




        return distance;
    }

    // count the number of each type then a simple greedy algorthim to select the next best option based on the current waypoint
    int day2_p2() {
        
        filesystem::path root = PROJECT_ROOT_DIR;
        filesystem::path file_path = root / "input" / "day2.txt";
        cout<< file_path << endl;
        
        ifstream file(file_path);

        if (!file.is_open()) {
            cerr << "Error: Could not open the file.\n";
            // return 1;
        }
        string text;
        while(getline(file, text)){
            cout << text << endl;
        }
        
        unordered_map<char,int> dict;
        dict['r'] = 0;
        dict['o'] = 1;
        dict['y'] = 2;
        dict['g'] = 3;
        dict['b'] = 4;
        dict['v'] = 5;

        array<int,6> count = {};
        int elements = 0;
        for(const auto& i: text){
            ++count[dict[i]];
            ++elements;
        }

        int distance = 0;
        int current = 0;
        while(elements > 0){
            if (count[current] > 0){
                distance += count[current]*6;
                elements -= count[current];
                count[current] = 0;
                
                
            }
            else{
                int next;
                for (int i = 5; i>0; --i){
                    next = (current+i)%6;
                    int next_distance;
                    if (count[next] > 0){
                
                         if(current > next){
                            next_distance = (next +6 - current) % 6;

                        }
                        else{
                            next_distance = (next - current) % 6;
                        }
                        distance += next_distance;
                        --elements;
                        --count[next];
                        current = next;
                        break;
                    }
                }
            }
        }
        

        return distance;
    }