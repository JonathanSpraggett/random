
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


// use seperate chaining and dynamic rehashing to solve the time complexity
class MyHashMap {
    size_t bucket_count = 1000;
    size_t elements = 0;
    vector<vector<pair<int,int>>> hash;
    
    size_t hash_function(int key) const{
        return key% bucket_count;
    }

    void rehash(){
        size_t new_count = bucket_count *2;
        vector<vector<pair<int,int>>> tmp(new_count);


        for(const auto& i: hash){
            for(const auto& [k, v]: i){
                tmp[k%new_count].emplace_back(k,v);
            }
        }
        hash = move(tmp);

        bucket_count *= 2;


    }


public:
    MyHashMap(size_t bucket_size=1000) : bucket_count(bucket_size), hash(bucket_size) {
        
    }
    
    void put(int key, int value) {
        auto& bucket = hash[hash_function(key)]; // get bucket

        // Find if key is in bucket
        auto it = find_if(bucket.begin(), bucket.end(), [key] (const auto& a) {return a.first == key;});

        if (it != bucket.end()){
            it->second = value; // if yes then update value
        }
        else{
            bucket.push_back({key, value}); // if no then add key, value pair
            ++elements;

            if (elements * 4 > bucket_count * 3){
                rehash();
            }
        }
    }
    
    int get(int key) {
        const auto& bucket = hash[hash_function(key)]; // get bucket
        // loop through bucket and use a lambda to search the key of each item
        auto it = find_if(bucket.begin(), bucket.end(),[key] (const auto& a){return a.first == key;} ); 
        if (it != bucket.end()){
            return it->second; // if found then return the value
        }
        return -1;
    }
    
    void remove(int key) {
        auto& bucket = hash[hash_function(key)]; // get bucket
        // check if in bucket
        auto it = find_if(bucket.begin(), bucket.end(), [key] (const auto& a) { return a.first == key;});

        //if yes then remove
        if (it != bucket.end()){
            *it = bucket.back();
            bucket.pop_back();
            --elements;
        }
        
    }
};

int main() {
   
    MyHashMap* obj = new MyHashMap();
    obj->put(1000000,1);
    cout << boolalpha << obj->get(1000000)<< endl;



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
