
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
void print(const auto& hash){
    for (const auto& i: hash){
        cout << i << endl;
    }
}
int main() {
    // init
    cout << "\ninit" << endl;
    unordered_set<int> hash;

    // insert
    cout << "\ninsert" << endl;

    hash.insert(3);
    hash.insert(2);
    hash.insert(1);

    print(hash);

    // delete
    cout << "\ndelete" << endl;

    hash.erase(2);
    print(hash);

    // check if exist
    cout << "\nexist" << endl;
    bool cond = hash.count(2) > 0;
    cout << boolalpha<< cond << endl;

    // size
    cout << "\nsize" << endl;
    cout << hash.size() << endl;

    // 6. iterate the hash set
    for (auto it = hash.begin(); it != hash.end(); ++it) {
        cout << (*it) << " ";
    }
    cout << "are in the hash set." << endl;
    // 7. clear the hash set
    hash.clear();
    // 8. check if the hash set is empty
    if (hash.empty()) {
        cout << "hash set is empty now!" << endl;
    }

    unordered_set<char> hash(jewels.begin(), jewels.end()); // can pass into hash set iterators to add automaztically



   



    // vector<int> nums = {1, 2, 3, 4, 5, 6, 7};


    // vector<int> nums = {-1, -100, 3, 99};
    // int k = 2;
    // int ans = minSubArrayLen(target, nums);
    // cout << "reuslt\n"  << ans <<endl;
    string s = "Let's take LeetCode contest";



    // string ans = reverseWords(s);
    // cout << "reuslt\n" << ans <<endl;

    // for (const auto& i : ans){
    //     cout << i << "\n";
    // }




    return 0;
}
