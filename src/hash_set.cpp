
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

// could store in an vector
class MyHashSet {
    size_t bucket_count = 1000;
    size_t elements = 0;
    vector<vector<int>> hash;
    
    size_t hash_function(int key) const{
        return key% bucket_count;
    }

    void rehash(){
        
        size_t new_count = bucket_count *2;

        vector<vector<int>> tmp_hash(new_count);

        for(const auto&i : hash){
            for(const auto&j : i){
                tmp_hash[j%new_count].emplace_back(j);
            }
        }
        
        hash = move(tmp_hash);
        bucket_count *= 2;
    }
public:
    MyHashSet(size_t bucket_size=1000): bucket_count(bucket_size),  hash(bucket_size) {

    }
    
    void add(int key) {
        
        if (!contains(key)){
            hash[hash_function(key)].push_back(key);
            ++elements;

            if(elements * 4 > bucket_count * 3){
                rehash();
            }
        }

        

        
    }
    
    void remove(int key) {
        auto& bucket = hash[hash_function(key)];
        auto it = find(bucket.begin(), bucket.end(), key);
            
        if (it != bucket.end()){
            *it = bucket.back(); // this copys the last element to the current iterator so we can remove it from the vector
            bucket.pop_back();
            --elements;

        }
        
    }
    
    bool contains(int key) {
        const auto& bucket = hash[hash_function(key)];

        auto it = find(bucket.begin(), bucket.end(), key);

        return it != bucket.end();
    }


    

};



int main() {
   
    MyHashSet* obj = new MyHashSet();
    obj->add(1000000);
    cout << boolalpha << obj->contains(1000000)<< endl;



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
