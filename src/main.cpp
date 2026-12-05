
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

using namespace std;

    // todo come back
    // 2 hash tables we store the character and a vectro of indexes then we compare the structure  with indexes if it matches it true
    bool isIsomorphic(string s, string t) {
        unordered_map<char, string> hash_s, hash_t;
        hash_s.reserve(s.size()); 
        hash_t.reserve(t.size()); 

        for(size_t i = 0; i< s.size(); ++i){
            hash_s[s[i]] += to_string(i);
            hash_t[t[i]] += to_string(i);
        }

        for(size_t i = 0; i< s.size(); ++i){
            if(hash_s[s[i]] != hash_t[t[i]]){
                return false;
            }
        }
        return true;

    }
    // hashmap with <string, int> loop through add the string and index to 2 hashtables then loop through first list and if the key exists in both hashes 
    // and its index sum is less then current min then clear the list and add the new min
    vector<string> findRestaurant(vector<string>& list1, vector<string>& list2) {
        int n = list1.size(), m = list2.size();
        if (m > n){ // switch inputs so that list1 is longer
            return findRestaurant(list2,list1);
        }

        unordered_map<string, int> hash1;
        hash1.reserve(n);

        for (size_t i = 0; i < n;++i){
            hash1.emplace(list1[i], i);

        }
        int min_index = INT_MAX;
        vector<string> result;
        result.reserve(m);
        for (size_t i = 0; i < m;++i){
            auto it = hash1.find(list2[i]);
            if(it!= hash1.end()){
                int sum = i + it->second;
                if (sum < min_index){
                    result.clear();
                    result.push_back(it->first);
                    min_index = sum;
                }
                else if ( sum == min_index) {
                    result.push_back(it->first);
                }
            }

        }
        return result;
    }
    // use a hash map to loop through the string and store the count in each chacter then loop throug hand return the index with the key == 1
    int firstUniqChar(string s) {
        array<int,26> count{};

        int n = s.size();
        
        for (const auto& i: s){
            count[ i - 'a']+=1; 
        }

        for (size_t i = 0; i < n; ++i){
            if (count[ s[i] - 'a'] == 1){
                return i;
            }
        }
        return -1;


    }
    // store the shorter array in a hashmap with the number as key and the value is the count
    // then loop through the second array and add it if its in the hash and sub the count when added so we can add dupes
    vector<int> intersect(vector<int>& nums1, vector<int>& nums2) {
        int n= nums1.size(), m= nums2.size();
        if (n < m ){
            return intersect(nums2,nums1);
        }
        unordered_map<int, int> hash;
        hash.reserve(n);

        for (const auto& i : nums1){
            ++hash[i];
        }

        vector<int> result;
        result.reserve(m);

        for (size_t i = 0; i< m; ++i){
            auto it = hash.find(nums2[i]);

            if (it != hash.end() && it->second > 0) {
                result.push_back(it->first);
                --it->second;
            }
        }

        return result;
        
    }
    // 1store the number and a vector of idx in a hash map then loop through each key check if theres any numbers that satisfy it
    //2sliding window but that would be O(k*n)
    // 3use hash to store the last seen number and idx and check if it sovles the cond all in 1 loop
    // hash set and sliding window
    bool containsNearbyDuplicate(vector<int>& nums, int k) {
        unordered_set<int> hash;        
        int n = nums.size();
        hash.reserve(k);
        if (k == 0) {
            return false;
        }

        for(size_t i = 0; i < n; ++i ){
            if (hash.count(nums[i]) > 0) {
                return true;
            }
            if(hash.size() >= k){
                hash.erase(nums[i-k]);
            }

            hash.insert(nums[i]);

        }

        
        return false;
    } 

    // use a hashmap to store the message and the next possible time stamp and check if its good
    class Logger {
    queue<pair<int, string>> q; // Expiry time and message
    unordered_set<string> hash; // Active messages
    public:
        Logger() {
            
        }
        
        bool shouldPrintMessage(int timestamp, string message) {
            while(!q.empty() && q.front().first <= timestamp){
                hash.erase(q.front().second);
                q.pop();
            }


            auto [it, insert] = hash.emplace(message);

            if (insert) { // when key does not exist
                q.push({timestamp+10, message});

                return true;
            }
            else{
                return false;
            }
        }
    };

    // they gave me the answer, but sort string add to hash map with index then the result is the individual groups
    vector<vector<string>> groupAnagrams2(vector<string>& strs) {
        unordered_map<string, vector<string>> hash;
        hash.reserve(strs.size());

        for (const auto& i: strs){
            string anagram = i;

            sort(anagram.begin(), anagram.end());

            hash[move(anagram)].push_back(i); // move to avoid deep copy
        }
        vector<vector<string>> result;
        result.reserve(hash.size());

        for(auto& [k,v] : hash){
            result.push_back(move(v)); // move to avoid deep copy
            
        }
        return result;
        
    }

    // instead of sortign add them to a freq array 
    vector<vector<string>> groupAnagrams(vector<string>& strs) {
        int n = strs.size();
        unordered_map<string, int> hash;
        vector<vector<string>> result;

        hash.reserve(n);
        string anagram(26, '\0');

        for ( auto& s: strs){
            fill(anagram.begin(), anagram.end(), '\0');

            for(const auto& c: s){
                ++anagram[c-'a'];
            }

            auto [it, insert] = hash.try_emplace(anagram, result.size());

            if(insert){
                result.emplace_back(1,move(s));
            }
            else{
                result[it->second].push_back(move(s));
            }
        }


        
        return result;
        
    }
int main() {

    // string s = "egg";
    // string t = "add";
    // string s = "leetcode";
    // cout << "reuslt\n"  << boolalpha<< ans <<endl;
    vector<string> strs = {"eat", "tea", "tan", "ate", "nat", "bat"};

    vector<vector<string>>  ans = groupAnagrams(strs);
    // cout << "reuslt\n"  << boolalpha<< ans <<endl;

    cout << "reuslt\n" <<endl;

    for (const auto& i : ans){
        for (const auto& j : i){
            cout << j << "  ";
        }
        cout <<"\n";
    }




    return 0;
}
