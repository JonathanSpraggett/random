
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



    // store in a hashmap with freq then iterator though and store the top 3 highest 
    int day1_p1() {
        
        filesystem::path root = PROJECT_ROOT_DIR;
        filesystem::path file_path = root / "input" / "day1.txt";
        cout<< file_path << endl;
        
        ifstream file(file_path);

        if (!file.is_open()) {
            cerr << "Error: Could not open the file.\n";
            // return 1;
        }
        unordered_map<int,int> hash;
        int id;
        while(file >> id){
            // cout << text << endl;
            hash[id] +=1;
        }

        for (const auto& [k,v]: hash){
            cout << k << " " << v << "\n";
        }
        vector<pair<int,int>> result(3);
        result[0].second = INT_MIN; 
        result[1].second = INT_MIN;
        result[2].second = INT_MIN;

        for(const auto& [key, value]: hash){
            if(value > result[0].second){
                result[2] = result[1];
                result[1] = result[0];
                result[0] = {key, value};
            }
            else if(value > result[1].second){
                result[2] = result[1];
                result[1] = {key, value};
            }
            else if(value > result[2].second){
                result[2] = {key, value};
            }

        }
        cout << "gg"<< endl;
        int sum = 1;
        for (const auto& [k,v]: result){
            cout << k << " " << v << "\n";
            sum*= k;
        }

        file.close();
        return sum;
    }

    // store in a hashmap with freq then iterator though and store the top 3 highest 
    int day1_p2() {
        string  text;
        filesystem::path root = PROJECT_ROOT_DIR;
        filesystem::path file_path = root / "input" / "day1.txt";
        cout<< file_path << endl;
        
        ifstream file(file_path);

        if (!file.is_open()) {
            cerr << "Error: Could not open the file.\n";
            // return 1;
        }
        unordered_map<int,int> hash;

        int id;
        while(file >> id){
            // cout << text << endl;
            hash[id] +=1;
        }

        for (const auto& [k,v]: hash){
            cout << k << " " << v << "\n";
        }
        vector<pair<int,int>> result(3);
        result[0].second = INT_MAX; 
        result[1].second = INT_MAX;
        result[2].second = INT_MAX;

        for(const auto& [key, value]: hash){
            if(value < result[0].second){
                result[2] = result[1];
                result[1] = result[0];
                result[0] = {key, value};
            }
            else if(value < result[1].second){
                result[2] = result[1];
                result[1] = {key, value};
            }
            else if(value < result[2].second){
                result[2] = {key, value};
            }

        }
        cout << "gg"<< endl;
        int sum = 1;
        for (const auto& [k,v]: result){
            cout << k << " " << v << "\n";
            sum*= k;
        }

        return sum;
    }
int main() {
   



    // vector<int> nums = {1, 2, 3, 4, 5, 6, 7};


    // vector<int> nums = {-1, -100, 3, 99};
    // int k = 2;
    // int ans = minSubArrayLen(target, nums);
    // cout << "reuslt\n"  << ans <<endl;
    string s = "Let's take LeetCode contest";


    int sum = day1_p1();
    cout << "reuslt\n" << sum <<endl;

    int sum2 = day1_p2();
    cout << "reuslt\n" << sum2 <<endl;
    // string ans = reverseWords(s);
    // cout << "reuslt\n" << ans <<endl;

    // for (const auto& i : ans){
    //     cout << i << "\n";
    // }




    return 0;
}
