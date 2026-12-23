#pragma once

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
using namespace std;

string mergeAlternately(string word1, string word2) {
        string result = "";
        int n = word1.length();
        int m = word2.length();
        int counter = 0;
        while (counter <= max(n,m)){
            if (counter < n) {
                result += word1[counter];
            }

            if (counter < m) {
                result += word2[counter];
            }
            counter +=1;

        }
        
        return result;

    }
bool checkStraightLine(vector<vector<int>>& coordinates) {
    
        double last_x = coordinates[1][0] , last_y = coordinates[1][1];
        double first_x = coordinates[0][0] , first_y = coordinates[0][1];

        double last_slope_dir = 0;
            // std::cout <<  slope << coordinates[coordinates.size() -1][1] - coordinates[0][1] << "  " <<  coordinates[coordinates.size() -1][0] - coordinates[0][0] << "Hello, from projects!\n";
         double last_slope ;
            if ((last_x - first_x) == 0) {
                last_slope = 0;
                last_slope_dir = 1;
        }
        else{
            last_slope = (last_y - first_y)/(last_x - first_x);
            last_slope_dir = 0;
            if (last_y - first_y == 0 ){
                last_slope_dir = -1;
            }
        }
        
        double last_b = first_y - last_slope*first_x;
        for (int i = 1; i < coordinates.size(); i++){
            
            last_x = coordinates[i][0] , last_y = coordinates[i][1];
            first_x = coordinates[i-1][0] , first_y = coordinates[i-1][1];
            double slope , slope_dir;
             if ((last_x - first_x) == 0) {
                slope = 0;
                slope_dir = 1;
            }
            else{
                slope = (last_y - first_y)/(last_x - first_x);
                slope_dir = 0;
                if (last_y - first_y == 0 ){
                slope_dir = -1;
                
                }
                
            }
            
            double b = first_y - last_slope*first_x;
            cout << slope <<"   " << last_slope <<"   " << b  <<"   " << last_b <<"   " << slope_dir  <<"   " << last_slope_dir<< endl;
            if (slope != last_slope ||  last_slope_dir != slope_dir){
                return false;
            }
            last_slope = slope;
            last_b = b;       
            last_slope_dir = slope_dir;     
        }
        return true;
        
    }

bool checkStraightLine2(vector<vector<int>>& coordinates) {

        if (coordinates.size() == 2){
            return true;
        }
        
        
        double x1 = coordinates[0][0] , y1 = coordinates[0][1];
        double x2 = coordinates[1][0] - x1 , y2 = coordinates[1][1] - y1;
        for (int i = 2; i < coordinates.size(); i++){
            double x3 = coordinates.at(i).at(0) - x1, y3 = coordinates.at(i).at(1) - y1;
            double cross = x2*y3 - y2*x3;
            if (cross != 0){
                return false;
            }
        }
       
        return true;
        
    }
   



using namespace std;

string longestCommonPrefix(vector<string>& strs) {
        string result = "";
        if ( strs.size() == 1){
            return strs[0];
        }

        for (size_t i = 0; i< strs[0].length(); ++i) {
            if (strs[0][i] == strs[1][i]){
                result += strs[0][i];
            }
            else{
                break;
            }

        }
        cout << "res: " << result << "\n";

        for (size_t i = 2; i< strs.size(); ++i) {
            
            if (result.empty()){
                break;
            }
            cout << "ind: " << strs[i].substr(0,result.length()) << "  " << result <<  "\n";
            if (strs[i].substr(0,result.length()) != result) {
                result.pop_back();
                 while (!result.empty()){
                    
                    if (strs[i].substr(0,result.length()) == result) {
                        break;
                    }
                    result.pop_back();
                 }
            }
        }

        return result;

    }

    vector<int> getConcatenation(vector<int>& nums) {
    vector<int> ans;
    size_t length = nums.size();
    ans.reserve(length*2);
    ans.insert(ans.begin(),nums.begin(), nums.end());
    ans.insert(ans.end(),nums.begin(), nums.end());
    
    return ans;
    }

    vector<int> shuffle(vector<int>& nums, int n) {
         vector<int> ans(n*2);

        for (size_t i = 0; i< n; ++i) {
            ans[2*i]= nums[i];
            ans[2*i+1] = nums[i+n];
        }   

        return ans;
    }

    // iterate through the vector and count how many current 1s and keep  a count of the max count.
    // when a 0 store if the current count is higher. after the loop compare the current and max and return the max.
int findMaxConsecutiveOnes(vector<int>& nums) {
        int count = 0, max_count = 0;
        
        for (const auto& i : nums){
            if (i == 1){
                count+= 1;
            }
            else{
                if (count > max_count) {
                    max_count = count;
                    
                }
                count = 0;
            }
        }
        if (count > max_count) {
            max_count = count;
                   
        }
        return max_count;
    }

 
    // one way would be to iterate through the array fidn the duplicate then sum the vector sub the duplicate and that minus the real sum is the missing number
    // 
    vector<int> findErrorNums(vector<int>& nums) {
        vector<int> hash(nums.size()+1,0);
        vector<int> result = {0 , 0};
        // edge case when first is not correct
        size_t n = nums.size();
        for (const auto& i: nums) {
            hash[i] += 1;
        }

        // for (const auto& [key, val]: hash) {
        //     cout << key << "  " << val << endl;
        // }

       for (size_t i = 1; i <  nums.size()+1; ++i) {
        
          
            if(hash[i] == 2) {
                result[0] = i;
            }
            
           else if (hash[i] == 0) {
            result[1] = i;
           }

        }
        return result;

    }
    // brute force o(2) by double for loop and store in array
    // sort and then iterate 
 vector<int> smallerNumbersThanCurrent(vector<int>& nums) {
        vector<int> result(nums.size());
        vector<int> sorted = nums;

        sort(sorted.begin(), sorted.end());


        for (size_t i = 0; i < nums.size(); ++i){
            auto it = lower_bound(sorted.begin(), sorted.end(), nums[i]);
            if (it != sorted.end() && *it == nums[i]){
                size_t ind = it - sorted.begin();
                result[i] = ind;
            }
            

        }
        return result;
    }

        vector<int> findDisappearedNumbers(vector<int>& nums) {
              vector<int> result;
            result.reserve((nums.size()));
            vector <int> hash;
            vector <bool> seen;
            seen.reserve((nums.size(),false));

            for (const auto& i : nums){
                seen[i] = true;
            }
      
            for (int i = 1; i < nums.size() +1; ++i){
                if (!seen[i]){
                    // cout <<i << endl;
                    result.push_back(i);
                }
            }
            return result;
        }
    
// brute force: make a for loop from 1 to n. a loop for the target vector if i in target then push else push pop
// reverse it: loop through target vector and can add to result vector the number of missing operations between numbers
vector<string> buildArray(vector<int>& target, int n) {
        vector<string> result;
        result.reserve(300);
        int last_num = 1;
        for (const auto& i :  target){
            int diff = i - last_num;
            if (diff == 0){
                result.emplace_back("Push");
            }
            else{
                for (int i = 0; i< diff; ++i){
                    result.emplace_back("Push");
                    result.emplace_back("Pop");
                }
                result.emplace_back("Push");
            }
           

            last_num = i+1;
            
        }
        return result;


    }
    //  store token in stack and then a operator comes pull the last 2 perform and push back on stack
    int evalRPN(vector<string>& tokens) {
        vector<int> stack;
        stack.reserve(tokens.size());

        for (const auto&i : tokens){

            if (i == "+"){
                int tmp1 = stack[stack.size() - 2]+stack.back();
                stack.pop_back();
                stack.pop_back();

                stack.push_back(tmp1);

            }
            else if (i == "-"){
                int tmp1 = stack[stack.size() - 2]-stack.back();
                stack.pop_back();
                stack.pop_back();

                stack.push_back(tmp1);

            }
            else if (i == "*"){
                int tmp1 = stack[stack.size() - 2]*stack.back();
                stack.pop_back();
                stack.pop_back();

                stack.push_back(tmp1);

            }
            else if (i == "/"){
               int tmp1 = stack[stack.size() - 2]/stack.back();
                stack.pop_back();
                stack.pop_back();

                stack.push_back(tmp1);

            }
            else{
                stack.push_back(stoi(i));
            }

        }
        return stack[0];
    }

    // seems like the last, store in a stack, keep a counter and add the remaining based on time jumps
    vector<int> exclusiveTime(int n, vector<string>& logs) {
        vector<int> counter(n, 0);

        vector<int> stack;
        stack.reserve(300);
        int last_time = 0;
        for (const auto& i : logs){
            size_t  idx1 = i.find(":");
            size_t  idx2 = i.find( ":",idx1+1);
            int func_id, time;
            from_chars(i.data(), i.data() + idx1, func_id);
            from_chars(i.data()+idx2+1, i.data() + i.size(), time);
        
            // cout << func_id << "  " << time << "  " << cmd <<endl;
            // cout<<stack.size() << endl;
             if (i[idx1+1] == 's') {
                if (!stack.empty()){

                    counter[stack.back()] +=time - last_time;
                }

                
                stack.push_back(func_id);

                last_time = time;
            }
            else{

                counter[stack.back()] += time - last_time+1;

                stack.pop_back();
                if (!stack.empty()){
                    last_time = time+1;
                }
                

            }
            
        }

        return counter;

        
    }
    // brute force loop through prices and a second loop after and break when either end or find a smaller or equal version O(n^2)
    // monotonic stack when a smaller number is compared pop all bigger numbers and keep the stack increasing from start O(n)
    vector<int> finalPrices(vector<int>& prices) {
        vector<int> result = prices;
        vector<int> stack;
        stack.reserve(prices.size());
        for (size_t i = 0; i< prices.size(); ++i){
            while(!stack.empty()) {
                auto& last_vec = stack.back();
                if (prices[i] <= prices[last_vec]){
                    result[last_vec] = prices[last_vec] - prices[i];
                    stack.pop_back();

                }
                else{
                    break;
                }
            }
            // cout<< prices[i] << endl;
            stack.emplace_back(i);
        }

        return result;
    }
    // brute force O(n^2) 2 loops to check
// monotonic stack descreasing to store the index and as you find  bigger numbers pop the smaller numbers 
 vector<int> dailyTemperatures(vector<int>& temperatures) {
        size_t n = temperatures.size();
        vector<int> result (n,0);
        vector<int> stack;
        stack.reserve(n);

        for (size_t i = 0; i< n; ++i) {
            while((!stack.empty()) && (temperatures[i] > temperatures[stack.back()])){
                result[stack.back()] = i - stack.back();
                stack.pop_back();

            }
            stack.emplace_back(i);
        }
        return result;
    }
    
// 
int largestRectangleArea(vector<int>& heights) {
    heights.push_back(0);
    size_t n = heights.size();
    vector<pair<int,int>> stack;
    stack.reserve(n);
    int max_area = 0;
    int area = 0;
    for (size_t i = 0; i < n; ++i ){
        int index = i;
        while(!stack.empty() && heights[i] < stack.back().first){
            int width = i - stack.back().second;
            area = width * stack.back().first;
            index =stack.back().second;
            stack.pop_back();
            if (area > max_area){
                max_area = area;
            }
            

        }

        stack.emplace_back(heights[i], static_cast<int>(index));
    }
        
    return max_area;    
    }

 // loop through it and keep a counter of 1 and when it breaks then reset counter and compare to max counter. after loop compare again then return.

 // loop through and convert the int to a string and count the length by module and increment counter

 // bruteforce is squaring all with a transform then resorting
 // since its sorted can kind of think of it as both sides are sorted so after you square you can compare with the other side of the array 
     vector<int> sortedSquares(vector<int>& nums) {
        // vector<int> ans;
        // transform(nums.begin(), nums.end(), back_inserter(ans), [] (const int& p) {return p*p;});
        
        // sort(ans.begin(), ans.end());
        // return ans;
        vector<int> ans(nums.size());


        int f_ptr=0, b_ptr= nums.size()-1;
        for (int i = nums.size()-1; i >= 0; --i){
            int sqr_f = nums[f_ptr]*nums[f_ptr], sqr_b = nums[b_ptr]*nums[b_ptr];
            if (f_ptr == b_ptr){
                ans[i] = sqr_f;
            }
            else if (sqr_f > sqr_b){
                ans[i] = sqr_f;
                f_ptr +=1;
            }
            else{
                ans[i] = sqr_b;
                b_ptr -=1;
            }

        }

        return ans;
        
    }

    // loop through and insert and keep trakc of the index so we dont keep adding, but pop so we stay the same size
    // loop throught and track the index of the zeros. then loop again 
    void duplicateZeros(vector<int>& arr) {
        int count = 0;
        int n = arr.size() ;
        for (size_t i = 0; i < n-count; ++i){
            if (arr[i]== 0 ){
                if (i==n-count-1){
                    arr[n-1] = 0;
                    n-=1;
                    break;
                }
               count += 1;

            }
        }
        int left = n - count-1, right =n-1;
        
        while(left != right && left >=0 && right >=0){
            if (arr[left]== 0){
               arr[right] = 0;
               right -= 1;
               arr[right] = 0;

            }
            else{
                arr[right] = arr[left];

            }
            right-=1;
            left-=1;
        }
      

    }
    // cut, append arrays then sort O(n^2)
    // store nums1 into its own array then use 2 ptrs as a way to track each array and compare the iterator O(n)
    void merge(vector<int>& nums1, int m, vector<int>& nums2, int n) {
        
        int m_ptr = m-1, n_ptr = n-1;
        for (int i = m+n-1; i >=0; --i){
            if (m_ptr == -1){
                nums1[i] = nums2[n_ptr];
                --n_ptr;
            }
            else if (n_ptr == -1){
                nums1[i] = nums1[m_ptr];
                --m_ptr;
            }
            else if (m_ptr >= 0 && nums1[m_ptr] > nums2[n_ptr]){
                nums1[i] = nums1[m_ptr];

                --m_ptr;
            }
            else{
                nums1[i] = nums2[n_ptr];
                --n_ptr;
            }
        }
    }

    //
 int removeElement(vector<int>& nums, int val) {
        int ptr = 0;
        for (int i = 0; i< nums.size(); ++i){
            if (nums[i] != val) {
                nums[ptr] = nums[i];
                ++ptr;
                
            }
        }
        return ptr;
    
        
    }

    //2 ptr 1 for the array 1 for the placement check if its more 
int removeDuplicates(vector<int>& nums) {
       int ptr1 = 0, ptr2= 1;
        while (ptr2 < nums.size()){
            
       if (nums[ptr1] < nums[ptr2]) {
          nums[ptr1+1] = nums[ptr2];
             ++ptr1;
             ++ptr2;
             
            }
            else{ ++ptr2;}
            
        }
        return ptr1+1;
        
    }

// brute force 2 loops  and check each O(n^2)
// binary search tree to check 
// sort array then 2 ptrs O(nlogn)
#include<unordered_set>
bool checkIfExist(vector<int>& arr) {
        unordered_set<int> hash;
        for (const auto& i : arr){
            if (hash.count(2*i) || ( i%2 == 0 &&hash.count(i/2))){
                return true;
            }
            hash.insert(i);

        }
        return false;

        // sort(arr.begin(),arr.end());
        // int n = arr.size();
        
        // for (size_t i = 0; i < n; ++i){
        //     int high = n-1, low = 0;
        //      while(low <= high ){
        //         int guess = low+(high-low)/2;
        //         if (2*arr[i] == arr[guess] && i != guess){
        //             return true;
        //         }
        //         else if (arr[guess] <  2*arr[i]){
        //                 low = guess+1;
        //         }
        //         else{
        //                 high = guess-1;
        //         }
        //      }
        // }
       
        // return false;
    }
// edge case check array is greater or equal to 3
//bruteforce loop through array and check the slope make sense with the rules 
// 2 ptrs compare until ou find when the slope changes O(n/2)
    bool validMountainArray(vector<int>& arr) {
        int n = arr.size();
        if (n < 3){
            return false;
        }
        
        int left = 0, right = n-1;
        while(left < n-1 && arr[left+1] > arr[left]) {
            ++left;
        }

        while(right >0 && arr[right-1] > arr[right]) {
            --right;
        }
      
        return left == right && left>0 && right <n-1;
            
    }
// going from back to front, put -1 at back, then we store the greatest value and override the current value
    vector<int> replaceElements(vector<int>& arr) {
        int max_elem = arr[arr.size()-1];
        arr[arr.size()-1] = -1;
        if (arr.size() == 1) return arr;

        for (int i = arr.size()-2; i>= 0 ; --i){
            if (arr[i] > max_elem){
                int tmp = arr[i];
                arr[i] = max_elem;
                max_elem = tmp;
            }
            else{
                arr[i] = max_elem;
            }
        }
        return arr;

    }

    // loop through keep a write ptr on 0 then a read ptr iteratoring through and swapping the values. 
void moveZeroes(vector<int>& nums) {
    int write = 0;
    for (int i = 0; i < nums.size(); ++i){
           if(nums[i] != 0) {
                swap(nums[write],nums[i] );
             
                ++write;
            } 
        }
  
        
    }

    // similar to last q: 2 ptrs, 1 at the begining, 1 going through and swapping when its even so even at start and odd at back. 
vector<int> sortArrayByParity(vector<int>& nums) {
    int write = 0;

    for (size_t i = 0; i< nums.size(); ++i){
        if (nums[i] % 2==0) {
            swap(nums[i], nums[write]);
            ++write;
        }

    }
    return nums;
        
    }
// easy sol is sort and compare O(nlogn)
int heightChecker(vector<int>& heights) {
        vector<int> copy = heights;
        sort(copy.begin(), copy.end());
        int count = 0;
        for (size_t i = 0; i < heights.size(); ++i) {
            if (heights[i] != copy[i]){
                ++count;
            }
        }
        return count;
    }
// bruteforce O(n^2) flip and check
// loop 1 to get zero index loop 2 to count groups of 0 and find max 
// as you loop through keep count of max, current one count and only reset when more the 1 0 comes
int findMaxConsecutiveOnes2(vector<int>& nums) {
    int max_one = 0, low = 0, z_idx = 0, total_z = 0, z_count = 0;
    

    for (int i = 0; i< nums.size();++i){
        if (nums[i] == 0){
            // cout<< "gfs " << i  << "  " << nums.size()<< endl;
            if (z_count == 0 ){
                z_idx = i;
            }
            ++z_count;
            ++total_z;
        }

        if (z_count == 2){
            int count = i - low;
            max_one = max(max_one, i - low);
            low = z_idx+1;
            --z_count;
            z_idx = i;


        }
    
    }
    
    if (total_z <= 1) return nums.size(); 
    max_one = max(max_one, static_cast<int>(nums.size()) - low);
    return max_one;


    

    
}
//loop through add to a set and then traverse it and find the 3rd largest
// loop through and store the 3 max numbers then and swap when you get new ones return O(n)
#include<set>
 int thirdMax(vector<int>& nums) {
    // set<int> s;
    // for (const auto& i : nums){
    //     s.insert(i);
    // }
    // if (s.size() >=3) {
    //     auto it = next(s.rbegin(),2);
    //     return *it;
    // }
    // else{
    //     return *s.rbegin();
    // }
        // int i = 4;
    // bool ii =  first == nullptr;
    // bool iiii = first
    // bool iii =  first == 0;
    // cout << first  << boolalpha<< ii  << " " << iii <<endl;
    // first  = &i;
    
    const int* first = nullptr, *second= nullptr, *third = nullptr;

    for (const auto& i : nums){
        //duplicates
        if ((first && i == *first) || (second && i == *second) || (third && i == *third)){
            continue;
        }


        // check for distintc
        if (first == nullptr || i > *first){
            third = second;
            second = first;
            first = &i;
        }
        else if (second == nullptr || i > *second) {
            third = second;
            second = &i;
        }
        else if (third == nullptr || i > *third) {
            third = &i;
        }


       
    }

    if (third == nullptr){
        return *first;
    }
    return *third;
    }
// yea hash it then go 1 to n and check if its there
// loop through add n+1 once to each index you find in array make sure to be able to minus n+1 if its been modified 
    vector<int> findDisappearedNumbers2(vector<int>& nums) {
        int n = nums.size();
        vector<int> result;
        result.reserve(n);

        for (size_t i = 0; i< n; ++i){
           
            int idx = abs(nums[i]);
            if (nums[idx-1] > 0){
                nums[idx-1] *= -1;
            }

        }
        for (size_t i = 0; i< n; ++i){
            if (nums[i] > 0){
                result.emplace_back(i+1);
            }
        }
        return result;
    }

    //bruteforce O(n^2) 1 loop on the pivot then another loop summing the sides
// 1 loop calculate the sum, 2nd loop keep a counter for left and right sums with math to calculate and update the sums then exit once rigth sum > left
int pivotIndex(vector<int>& nums) {
    int n = nums.size();
   
    if (n == 1){
        return 0;
    }
     int sum =accumulate(nums.begin(), nums.end(), 0);
    int left_sum = 0, right_sum = sum;
    for (size_t i = 0; i < n; ++i){
        right_sum -=nums[i];
        left_sum = sum - right_sum - nums[i];
        if (left_sum == right_sum){
            return i;
        }
    }
    return -1;


        
    }

    // loop to get max, then loop and check if all values are 2x  less then  max
    int dominantIndex(vector<int>& nums) {
        auto it = max_element(nums.begin(), nums.end());
        int max_idx = distance(nums.begin(), it);

        for (const auto& i : nums){
            if (i == nums[max_idx]) {
                continue;
            }
            else if (i*2 > nums[max_idx]){
                return -1;
            }
        }
        return max_idx;

        
    }
    // could convert to string then to int but breaks at large number
    // loop from right to left and check if you need to keep expanding up when you add 1
     vector<int> plusOne(vector<int>& digits) {
       
        int add = 1;
        for (int i = digits.size()-1; i >= 0; --i ){
            if (add == 1){
                if (digits[i] == 9){
                    digits[i] = 0;
                }
                else{
                    ++digits[i];
                    add = 0;
                }
            }
            
        }
        if (add > 0) {
             digits.insert(digits.begin(),1);
        }
        return digits;
        
    }
    // find the rules to find the next index based on the previous and are you going up and down
    vector<int> findDiagonalOrder(vector<vector<int>>& mat) {
        vector<int> ans;
        int m = mat.size(), n = mat[0].size();
        ans.reserve(m*n);

        // edge case if 1 dim

        if (m == 1){
            for (const auto& i: mat[0]){
                ans.emplace_back(i);
            }
            return ans;
        }
        else if (n == 1){
            for (const auto& i: mat){
                ans.emplace_back(i[0]);
            }
            return ans;
        }

        bool up = true;
        int row = 0, col = 0, diag_idx = 1;
        // cout<< mat[0].size() << endl;
        ans.emplace_back(mat[row][col]);
        // ++row;
        int max_diag = max(m,n)-1;

        while(ans.size() < m*n){
            // add the first element based on going up or down and if we hit the limit
            
            if (up) {
                if (col < n-1){
                    ++col;

                }
                else if (row < m-1){
                    ++row;
                }
                
            }
            else{
                if (row < m-1){
                    ++row;
                }
                else if (col < n-1){
                    ++col;

                }
            }
            
            
            // add the remaining based on the diag row since that tells  us  how many we need to add
            ans.emplace_back(mat[row][col]);
            up = !up;
            int r = row, c = col;
            while(true){
                
                if (up) {
                    --r;
                    ++c;       
                }
                else{
                    ++r;
                    --c;
                }
                if ( r < 0 || r >= m ||  c < 0 || c >= n){
                        break;

                }

                ans.emplace_back(mat[r][c]);
                row = r;
                col = c;
  

            }
            
        }

        return ans;
    }

    //  cases m=n,  m=1 or n= 1 or m!=n  loop keep counter for row and col, and dir and keep iterating until you hit a limit 
    // then change dir. keep ints for the walls of the matrix and when you change dir you can dec them until the end
    vector<int> spiralOrder(vector<vector<int>>& matrix) {

        int m = matrix.size(), n = matrix[0].size();
        vector<int> ans;
        ans.reserve(m*n);

        int r = 0, c = 0, dir = 0, right_limit = n-1, down_limit = m-1, left_limit = 0, up_limit=1;
        ans.emplace_back(matrix[r][c]);

        while(ans.size() < m*n){
            // ans.emplace_back(matrix[r][c]);

            switch (dir){
                case 0:
                    while(c< right_limit){
                        ++c;
                        ans.emplace_back(matrix[r][c]);
                    }
                    //ans.emplace_back(matrix[r][c]);
                    ++dir;
                    --right_limit;
                    // if (c == right_limit){
                    //     ++dir;
                    //     --right_limit;
                    // }
                    // else{
                    //     ++c;
                    // }
                    break;
                case 1:
                    while(r< down_limit){
                        ++r;
                        ans.emplace_back(matrix[r][c]);
                        
                    }
                    // ans.emplace_back(matrix[r][c]);
                    ++dir;
                    --down_limit;
                    break;
                case 2:
                    while(c > left_limit){
                        --c;
                        ans.emplace_back(matrix[r][c]);
                    }
                    // ans.emplace_back(matrix[r][c]);
                    ++dir;
                    ++left_limit;
                    break;
                case 3:
                    while(r > up_limit){
                        --r;
                        ans.emplace_back(matrix[r][c]);
                        
                    }
                    // ans.emplace_back(matrix[r][c]);
                    dir = 0;
                    ++up_limit;
                    break;

            }
                

        }
        return ans;
        
    }
    // edge case for n <=2, loop through the rows and 
    vector<vector<int>> generate(int numRows) {
        vector<vector<int>> ans;
        vector<int> rows = {1};
        ans.reserve(numRows);

        for (int row = 0; row<  numRows;++row){
            ans.emplace_back(row + 1, 1);
            for (int col = 1; col < row; ++col){
                ans[row][col] = ans[row-1][col-1] + ans[row-1][col];
            }
        }

        return ans;
    }
    #include<bitset>
    // like plus one. could convert or could go from right to left and count for the carry forward, 3 main cases
    //2 ptrs to the end of the strings and we compare store results from the adding
    string addBinary(string a, string b) {
        // int numA = stoi(a, nullptr, 2);  // Convert binary string to integer
        // int numB = stoi(b, nullptr, 2);  // Convert binary string to integer
        // int sum = numA + numB;           // Sum the integers
        // if (sum == 0) return "0";
        // string binary =
        //     bitset<32>(sum).to_string();  // Convert sum to binary string
        // return binary.substr(binary.find('1'));


        string result;
        int m = a.size()-1, n = b.size()-1, carry = 0;

        if (n > m) {
            return addBinary(b,a);
        }


        for (int i = m; i >= 0; --i){
            if(a[i] == '1') {
                ++carry;
            }
            if (n >= 0 && b[n] == '1') {
                ++carry;
            
            }
            --n;

            if (carry % 2 == 0) {
                result+="0";
            }
            else{
                result+="1";
            }
            carry/=2;
        }
      
       if (carry == 1){
            result+="1";
       }
       reverse(result.begin(), result.end());
       return result;

    }

    string longestCommonPrefix2(vector<string>& strs) {
        if ( strs.size() == 1){
            return strs[0];
        }
        int j = 0;
        strs[0] = strs[0].substr(0,strs[1].length());
        cout<<strs[0]<<endl;
        for (size_t i = 0; i< strs[0].length(); ++i) {
            
            if (strs[0][i] == strs[1][i]){
                j = i+1;
                continue;
            }
            
            break;

        }

        cout<<j<<endl;
        strs[0] = strs[0].substr(0,j);
        cout<<strs[0]<<endl;
        for (size_t i = 2; i< strs.size(); ++i) {
            
            if (strs[0].empty()){
                break;
            }
            // cout << "ind: " << strs[i].substr(0,result.length()) << "  " << result <<  "\n";
            if (strs[i].substr(0,strs[0].length()) != strs[0]) {
                strs[0].pop_back();
                 while (!strs[0].empty()){
                    
                    if (strs[i].substr(0,strs[0].length()) == strs[0]) {
                        break;
                    }
                    strs[0].pop_back();
                 }
            }
        }

        return strs[0];
    }
    // sliding window based on the needle
    int strStr(string haystack, string needle) {
        
        int n = needle.size(), m = haystack.size();

        for (size_t i = 0; i<= m - n; ++i){
            for (size_t j = 0; j< n; ++j){
                if(needle[j] != haystack[i+j]){
                    break;
                }

                if (j == n-1){
                    return i;
                }
            }
            
        }
        return -1;

    }
    // 2 ptrs, 1 at begin, 1 at end and swap with a tmp.
    void reverseString(vector<char>& s) {
        int left = 0, right = s.size()-1;

        while (left < right) {
            swap(s[left], s[right]);
            ++left;
            --right;
        }
        
        
    }
    // if i could use space then could put it into a hash where i do each element - the taerget then search for a key while going through every key. this would be O(n)
    // 2 loops O(n^2)
    // 2 ptrs, 1 at end 1 at start, traverse te end until its less or equal to the target then check if the left + right ptr = target,
    // if less then inc left, if more then dec right should be O(n)
    vector<int> twoSum(vector<int>& numbers, int target) {
        int left = 0, right = numbers.size()- 1;
        while (left < right){

            int sum = numbers[left] + numbers[right];
            if (sum == target){
                return {left+1, right+1};
            }
            else if (sum < target){
                ++left;
            } 
            else{
                --right;
            }

        }
        return {-1,-1};
    }

    // breuteforce 2 loops O(n^2)
    // sort then 2 ptrs O(nlogn)
    // sliding window 2 ptrs 1 at start, 1 at end and keep adding till we are over the target and keep count oif min size

    int minSubArrayLen(int target, vector<int>& nums) {
        int left = 0, min_size = numeric_limits<int>::max(), sum = 0, n = nums.size();

        for (int right = 0; right < n; ++right){
            sum += nums[right];
            while(sum >= target){
                min_size = min(min_size, right-left+1);
                sum-=nums[left];
                ++left;
            }
        }
        
        
        if (min_size == numeric_limits<int>::max()){
            return 0;
        }
        return min_size;
        
    }
    // breute force shift all elements by 1 to the right k times
    // find the new index for each by eqn then if dont care of space can make a new array or swap based on the new 0 index
    // reverse each group then reverse the array

    
    void rotate(vector<int>& nums, int k) {
        int n = nums.size(), left = 0, right = n-k % n;

        int left_size = right, right_size =n - right;
        cout << "left_size: " << left_size << " right_size: " << right_size << endl;
        // for (left = 0; left < right; ++left){
        //     swap(nums[left], nums[right]);
        //     ++right;
        //     --left_size;
        // }
        reverse(nums.begin(),nums.begin() + right);
        reverse(nums.begin()+right,nums.end());
        reverse(nums.begin(),nums.end());
        cout << "left_size: " << left_size << " right_size: " << right_size << endl;
        cout << "left: " << left << " right: " << right << endl;
        // for ( right = left+1; right < n; ++left){
        //     swap(nums[left], nums[right]);
            
        //     right = right+1 +k % n;
        // }



        
    }
    // same as pascal triangle but only send the ith row.
    // can only keep the last ith row and remove the rest
    // can keep adding from behind so we dont overwrite  the needed memory. 
    // dynamic programming and keep adding till at the end
    vector<int> getRow(int rowIndex) {

        vector<int> result(rowIndex+1,1);
        for (int row = 1; row <= rowIndex; ++row){

            for (int col = row-1; col >0; --col){
                result[col] +=  result[col-1];

            }
        }

        return result;
    }
    // loop to find all the index of spaces then concat the words in reverse
    // loop through and store words in a vector then loop through the vector backwords and concat to stri
    string reverseWords2(string s) {
        istringstream iss(s);
        vector<string> tokens;
        string token;
        while (iss >> token) {
            tokens.push_back(std::move(token));
        }
        string result;
        for (int i = tokens.size() -1; i>0; --i){
            result += tokens[i];
            result += " ";
        }
        result += tokens[0];

        return result;



        
    }
    //reverse string, reverse the words, then shift into correct location
    // then 2 ptrs 1 at start of the word then the other at the end
    string reverseWords3(string s) {


        reverse(s.begin(), s.end());
        int n = s.size();
        int left = 0, right = 0;
        while(right < n){

            // go to new word
            while(right < n && s[right] == ' ') {
                ++right;
            }

            if (right == n) break;

            // insert space
            if (left != 0) {
                s[left] = ' ';  
                ++left;
            }

            int start = left;

            // copy word to front
            while(right < n && s[right] != ' '){
                s[left] = s[right];
                ++left;
                ++right;
            }

            reverse(s.begin()+start, s.begin()+left);


        }

       
        s.resize(left);
        
        return s;
        

        
    }
    //loop through, find end of word then reverse.
    string reverseWords(string s) {
        int left = 0, n = s.size();
        for (int i = 0; i<= n; ++i){
            if(s[i]==' ' ||i == n ){
                reverse(s.begin()+left,s.begin()+i);
                left = i+1;
            }
        }
        return s;
    }

   

        // use a hashset and return true if a dupe is found
    // could use a freq
    bool containsDuplicate(vector<int>& nums) {
        unordered_set<int> hash;
        hash.reserve(nums.size());
        for(const auto& i :nums){
            if(hash.count(i) > 0){
                return true;
            }
            hash.insert(i);
        }
        return false;
        
    }
    // hashset insert if not in set, remove it if it is, then the only remaing would be the single
    int singleNumber2(vector<int>& nums) {
        unordered_set<int> hash;
        hash.reserve(nums.size());
        for (const auto& i: nums) {
            if(hash.count(i) <=0 ){
                hash.insert(i);
            }
            else{
                hash.erase(i);
            }
        }
        return *hash.begin();

    }

    // use xor to sum the vector since x^0 = x and x^x = 0 the remaining will be the single number
    int singleNumber(vector<int>& nums) {

        int sum = 0;
        for (const auto& i: nums){
            sum^= i;
        }
       return sum;

    }
    // go through array 1 add all to a hashset , then go through array2 and add it to a different hashset and array2hash is the answer

    // copy array 1 into a set, then loop through array 2 and if its in the set then add to vector and remove from set so we dotn double count
    vector<int> intersection(vector<int>& nums1, vector<int>& nums2) {
        unordered_set<int> arr1(nums1.begin(), nums1.end());
        vector<int> result;
        result.reserve(arr1.size());

        for(const auto& i: nums2){
            if(arr1.count(i) > 0){
                arr1.erase(i);
                result.emplace_back(i);
            }
        }

        return result;
        
    }

    // kep a hashset of resultant numbers and end the loop when a dupe is here or == 1
    bool isHappy(int n) {
        unordered_set<int> hash;
        while( n != 1 && hash.count(n) <= 0){// keep going while not 1 or if its a new number
            hash.insert(n);
            //string
            // string digits = to_string(n);
            // n=0;
            // for(const auto& i: digits){
            //     int num = i -'0';
            //     n+= num*num;
            // }
            //math
            int sum=0;
            while(n > 0){
                int remainder = n%10;
                n /= 10;
                sum+= remainder*remainder;
            }
            n = sum;

 
        } 
        return n== 1;
    }

    // use a hashmap to store the key and the index, then loop through the vector again but this time check if the target-key exists then return the indexs
    vector<int> twoSum(vector<int>& nums, int target) {
        unordered_map<int, int> hash;
        hash.reserve(nums.size());

        for(int i = 0; i< nums.size(); ++i){
            auto it = hash.find(target-nums[i]);
            if( it != hash.end()){
                return {i, it->second};
            }
            hash.insert(make_pair(nums[i],i));
            
        }

        // for(int i = 0; i< nums.size(); ++i){
        //     auto it = hash.find(target-nums[i]);
        //     if( it != hash.end() && i != it->second){
        //         return {i, it->second};
        //     }
        // }

        return{-1,-1};
    }

  // use a hash map to store the number and freq go through the nums again and store the highest freq
    // could add every number to result vector then sort and delete till its k length but that would be O(n^2logn)
    // the best way is to use a heap as its O(logn) insert and delete
    vector<int> topKFrequent2(vector<int>& nums, int k) {
        vector<int> result;
        result.reserve(k);

        unordered_map<int,int> hash;
        hash.reserve(nums.size());

        priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> min_heap;

        for(const auto& i: nums){
            ++hash[i];
        }

        for(const auto& [key,v]: hash){
            min_heap.push({v,key});
            if(min_heap.size() > k){
                min_heap.pop();
            }
        }
        while(!min_heap.empty()){
            result.push_back(min_heap.top().second);
            min_heap.pop();
        }

        return result;



    }
    // instead of a heap could convert the hash to a vector, sort and move the top k elements to result
    vector<int> topKFrequent(vector<int>& nums, int k) {
        

        unordered_map<int,int> hash;
        hash.reserve(nums.size());

        for(const auto& i: nums){
            ++hash[i];
        }
        vector<pair<int,int>> tmp(hash.begin(), hash.end());
        sort(tmp.begin(), tmp.end(), [] (const auto& a, const auto& b) { return a.second > b.second;}); // sort by lambda using the freq as a way to sort

        vector<int> result;
        result.reserve(k);
        for (auto it = tmp.begin(); it != tmp.begin()+k; ++it ){
            result.push_back(it->first);
        }
       
      

        return result;



    }
    // we use a hahsmap to store the number and the index in a vector then when we remove we swap the back vector with the elelemtn we want to delete
    // then make sure update the new indexs for the moved 
    class RandomizedSet {
        unordered_map<int, int> hash;
        vector<int> elements;
        random_device rd;
         mt19937 gen;
    public:
        RandomizedSet() : gen(rd()){

        }
        
        bool insert(int val) {
            auto [it, insert] = hash.try_emplace(val,elements.size());
            if (insert){
                elements.push_back(val);
            }

            return insert;
            
        }
        
        bool remove(int val) {
            auto it = hash.find(val);
            if(it != hash.end()){
                hash[elements.back()] = it->second; // place the array index of last element to the removed element current idx
                elements[it->second] = elements.back(); // set the current element to the back element, copying it to the right position
                elements.pop_back(); // pop back element to remove from array

                hash.erase(it); 
                return true;
            }
            return false;
        }
        
        int getRandom() {
            uniform_int_distribution<> dist(0,elements.size() - 1);
            // auto it = hash.begin();
            // advance(it, idx); // moves iterator  idx forward
            // it = next(it, idx); // create a new iterator at idx steps ahead
            
            return elements[dist(gen)];
            
        }
    };

    // hashmap of the abrev and a hashset of string in abrev to handle dupe
    // remove the hashset with a pair of string and bool
    class ValidWordAbbr {
        unordered_map<string,pair<string,bool>> hash;
    public:
        ValidWordAbbr(vector<string>& dictionary) {
            hash.reserve(dictionary.size());
            for(auto& i : dictionary){
                string ab = abrev(i);
                auto [it, insert] = hash.try_emplace(move(ab), i,true);
                if (!insert && i != it->second.first){
                    it->second.second = false;
                }


            }
            
        }
        
        bool isUnique(string word) {

            string ab = abrev(word);
            auto it = hash.find(ab);

            if (it == hash.end()){ 
                return true;
                
            }
            // if word == word in hashmap and the abr is still unique
            return it->second.second && it->second.first == word;
       
            
     
        }

        string abrev(const string& word){
            int n = word.size();
            if (n <= 2){
                return word;
            }
           return  word.front() + to_string(n - 2) + word.back();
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
    // go through each row, col and block, add to hash set and return false if a dupe is found
    bool isValidSudoku(vector<vector<char>>& board) {
        unordered_set<int> hash;
        hash.reserve(9);
        // row
        for (auto& i : board){
            hash.clear();
            for (auto &j:i){
                if(j != '.'){
                if (hash.count(j) > 0){
                    return false;
                }
                hash.insert(j);}
            }
        }
        
        //col
        for (size_t col = 0; col< 9;++col){
            hash.clear();
            for (size_t row = 0; row < 9; ++row){
                if(board[row][col] != '.'){
                if(hash.count(board[row][col]) > 0){
                    return false;
                }
                hash.insert(board[row][col]);}
            }
        }
        // square
        for (size_t col = 0; col < 9; col+=3){
        for(size_t row = 0; row < 9; row+=3){
            hash.clear();
        for (size_t i = row; i < row+3; ++i){
            for(size_t j = col; j < col+3; ++j ){
                if(board[i][j]!= '.'){
                if(hash.count(board[i][j]) > 0){
                    return false;
                }
                hash.insert(board[i][j]);}
            }
            
        }
        }}
        
        return true;
    }
  
    // can differ based on length and then grouping of letter positions
    // brute force take each str then cycle them until it repats then add that to a hash and as you go through the vector add them to their buckets
    // mauybe we can design a key based on  on a string where we encode the spacing, hash key is the spacing pattern and the value is the vector index
    vector<vector<string>> groupStrings(vector<string>& strings) {
        vector<vector<string>> result;
        unordered_map<string,int> hash;

        int n = strings.size();
        result.reserve(n);
        hash.reserve(n);


        for (size_t i = 0; i < n; ++i){
            // convert to spacing
            string space;
            for (size_t j = 1; j < strings[i].size(); ++j){
                int diff = (strings[i][j] - strings[i][j-1]+26) % 26; // add 26 so when we get negatives and mod by 26 it shifts the negative value into positive making ba go from 0-1 to 025
                space += static_cast<char>('a' + diff);
            }
            // iterator, bool if true then the key not exists and it was insertd in the hash
            auto [it, insert] = hash.try_emplace(space, result.size());

            if(insert){// if key does not exist, create a new vector of the string
                result.emplace_back();
            }
            
            result[it->second].push_back(move(strings[i]));
            
            
        }
        return result;
        
    }

    // store the jewels in a hash set then loop through stones and count if its in the set
    int numJewelsInStones(string jewels, string stones) {
        unordered_set<char> hash(jewels.begin(), jewels.end()); // can pass into hash set iterators to add automaztically
        int count = 0;

        for(const auto& i : stones){
            if(hash.count(i) > 0){
                ++count;
            }
        }
        return count;

        
    }
    // sliding window + hash map. 1 ptr at beginign and 1 ptr extending when a dupe is detected then the left ptr is now the dupe index + 1
    // remove erasing by jumping the left ptr to the right and logic to  determine if a new 
    // replace hash with a 256 array that contains the 
    int lengthOfLongestSubstring(string s) {
        array<int,256> hash;
        hash.fill(-1);
        int n = s.size();

        int left = 0, longest = 0;
        for (int right = 0; right < n; ++right){
            unsigned char c = s[right];
            if (hash[c] >= left){ // only duplicate if the key exists and the idx is in range
                longest = max(longest, right - left);
                left = hash[c]+1;
            }
          
            hash[c] = right; // update 
        }

        longest = max(longest, n - left);
        
        return longest;
        
    }

    // sliding window + hash map. 1 ptr at beginign and 1 ptr extending when a dupe is detected then the left ptr is now the dupe index + 1
    // remove erasing by jumping the left ptr to the right and logic to  determine if a new 
    int lengthOfLongestSubstring_hash(string s) {
        unordered_map<char, int> hash;
        int n = s.size();
        hash.reserve(n);

        int left = 0, longest = 0;
        for (int right = 0; right < n; ++right){
            auto [it, insert] = hash.try_emplace(s[right], right);

            if (!insert && it->second >= left){ // only duplicate if the key exists and the idx is in range
                longest = max(longest, right - left);
                left = it->second+1;
            }
          
            it->second = right; // update 
        }

        longest = max(longest, n - left);
        
        return longest;
        
    }
// we use a hashmap to store numbers and freq and in find we go through hahsmap and check 
// if target - index is in the set and that its not itself if its onl been seen once
class TwoSum {
  unordered_map<long,int> hash;
public:
    TwoSum() {
        
    }
    
    void add(int number) {
        ++hash[number];
    }
    
    bool find(int value) {
        
        for(const auto& [k,v] : hash){
            auto it = hash.find(value - k);
            if (it != hash.end() && (k != it->first || v > 1) ){
                return true;
            }
        }
        return false;
    }
};
// we use dfs and store each structure as the key using 
struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;

    TreeNode() : val(0), left(nullptr), right(nullptr) {}

    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}

    TreeNode(int x, TreeNode* left, TreeNode* right)
        : val(x), left(left), right(right) {}
};
class Solution {
public:
    // use dfs to explore the left and right sides of the tree. if its a leaf then return a null for the potential left and right leafs of the node
    // when the left and right have been traversed we make a new key with encoding root,left,right and test to see if its in the hashtable
    // if its in then we add it to the hashset so we can return the node in the list.
    // we can remove the hashset by turning the hashtable to count the frequency and add to result vector when we find the first dupe
    // everytime i create a key and store it in a hash it copies the entire subtrees meaning it can explode in length making the sol O(n^2)
    // can optimize by relating each string to an id and returning that so we dont have an ever increasing return size by left_id,root,right_id
    int dfs(TreeNode* node, unordered_map<string, pair<int,int>>& hash,vector<TreeNode*>& ans) {
        if(node == nullptr){ // when null return a string to represenst
            return 0;
        }
        int left_subtree = dfs(node->left, hash, ans); // head to the left until end
        int right_subtree = dfs(node->right, hash, ans); // head to the right until end

        string key = to_string(node->val) +"," +  to_string(left_subtree) + "," + to_string(right_subtree);

        auto [it, insert] = hash.try_emplace(move(key), hash.size()+1, 1);
        
        if (!insert && ++it->second.second == 2){
            ans.push_back(node);
        }

        
        return it->second.first;
    }
    vector<TreeNode*> findDuplicateSubtrees(TreeNode* root) {
        vector<TreeNode*> ans;
    
        unordered_map<string, pair<int,int>> hash; // stores the triplet string key, triplet id, and count

        dfs(root, hash, ans);
        
        return ans;
        
    }
};

    
    //brute force 3 ptrs O(n^3)
    // sort array store the nums in a hashset then 2 ptrs 1 at begin 1 at end then check if missing number is in hash set, 
    // if too small inc left, too big inc right

    // better way is to loop through the array with a fixed ptr and then solve the 2 ptr problem with the remaining indexes 
    // starting from fixed+1 to n-1
    vector<vector<int>> threeSum(vector<int>& nums) {
        vector<vector<int>> result;
        sort(nums.begin(), nums.end());

        for (int fixed = 0; fixed < nums.size() - 2; ++fixed) {
            if (fixed > 0 && nums[fixed] == nums[fixed-1]){
                continue;
            }

            int left = fixed+1, right =nums.size()-1;
             int target = -nums[fixed];
             while (target <= 0 && left < right){
               
                int sum = nums[right] + nums[left];

                if(sum == target){
                    result.push_back({nums[right], nums[left], nums[fixed]});
                    while (left < right && nums[left] == nums[left+1]){
                        ++left;
                    }
                    ++left;
                }
                else if (sum > target){
                    --right;
                } 
                else{
                    ++left;
                } 
            }
            
            
        }
    

        return result;

        
    }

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
    

    // same as 3 sum but with another fixed loop
    // can use the max and min number to stop seaches when the target is not within range
    vector<vector<int>> fourSum(vector<int>& nums, int target) {
        vector<vector<int>> result;
        sort(nums.begin(), nums.end());

        int n = nums.size();
        for (int fixed_1 = 0; fixed_1 < n-3; ++fixed_1){ // n-3 because the 3 other ptrs in front
            if (fixed_1>0 && nums[fixed_1] == nums[fixed_1-1]){ // go to next unique
                    continue;
                }

                long long min_sum = static_cast<long long>(nums[fixed_1]) + nums[fixed_1 + 1] + nums[fixed_1 + 2] + nums[fixed_1 + 3];

                long long max_sum = static_cast<long long>(nums[fixed_1]) + nums[n-1] + nums[n-2] + nums[n-3];
                // break out because if the min sum is greater then target because going more to the right will only increase the sum
                if (min_sum > target) { 
                    break;
                }
 
                if (max_sum < target){ // we need a bigger number
                    continue; 
                }

            for (int fixed_2 = fixed_1 + 1; fixed_2 < n-2; ++fixed_2){
                if (fixed_2>fixed_1 + 1 && nums[fixed_2] == nums[fixed_2-1]){ // go to next unique
                    continue;
                }

                long long min_sum = static_cast<long long>(nums[fixed_1]) + nums[fixed_2] + nums[fixed_2 + 1] + nums[fixed_2 + 2];

                long long max_sum = static_cast<long long>(nums[fixed_1]) + nums[fixed_2] + nums[n-1] + nums[n-2] ;

                // break out because if the min sum is greater then target because going more to the right will only increase the sum
                if (min_sum > target) { 
                    break;
                }
 
                if (max_sum < target){ // we need a bigger number
                    continue; 
                }

                int left = fixed_2 + 1, right = n-1;
                long long targets = static_cast<long long>(target) - nums[fixed_1] - nums[fixed_2];
                while(left < right) {
                    long long sum = static_cast<long long>(nums[left]) + nums[right];

                    if(sum == targets){
                        result.push_back({nums[left], nums[right], nums[fixed_1] , nums[fixed_2]});

                        while(left<right && nums[left] == nums[left+1]){ // wont overflow because left< right
                            ++left;
                        }
                        ++left;
                    }
                    else if(sum < targets) {
                        ++left;
                    }
                    else {
                        --right;
                    }
                }
            
            }
        }

        return result;
     } // todo make it generic

    // use a hashmap to count  freq in the fourth array, triple for loop on the first 3 and hashmap find for the 4th O(n^3) time limit exceed
     //O(n^2) use 1 hashmap to have the sums of the first 2 arrays then another for the other 2 arrays then loop though hashmap 1 and check if hashmap2 has a sum 
    // can eliminate a loop by storing the first hahsmap and when on the second loop compare with every new sum 
    //todo precomputing combinations in a hash map to eliminate nested loops.
     int fourSumCount(vector<int>& nums1, vector<int>& nums2, vector<int>& nums3, vector<int>& nums4) {
        int result = 0, n = nums1.size();

        unordered_map<int,int> hash1;
        hash1.reserve(n*n);

        for (const auto& i: nums1){
            for (const auto& j: nums2){
                ++hash1[i + j];
            }
        }
        
        for (const auto& i: nums3){
            for (const auto& j: nums4){
                int sum = i + j;
                auto it = hash1.find(-sum);

                if (it != hash1.end()){
                    result+= it->second;
                }
            }
        }
        return result;

        
    }
      struct ListNode {
        int val;
        ListNode *next;
        ListNode(int x) : val(x), next(NULL) {}
    };
    // 2 pointewrs, 1 move 1 step, 1 move 2 step get in O(N)
    bool hasCycle(ListNode *head) {
        ListNode* left = head;
        ListNode* right = head;

        while(right && right->next){// check if right is not currently null and if right's next move will not be null
            
            left = left->next; // move 1
            right= right->next->next; // move 2

            if(left == right){ // they overlap so cycle detected
                return true;
            }
        }

        return false;
  
    }
    // brute force is a hash set of nodes and when we find a duplicate we return the node
    // 2 ptrs, floyd cycle detection alg, the distance from the head to start of cycle is the same from the collision + cycles to the start of cycle
    // after we find the collision we make left pt at start and right stay and we move both 1 step
    ListNode *detectCycle(ListNode *head) {
        ListNode* left = head;
        ListNode* right = head;
        while(right && right->next){// check if right is not currently null and if right's next move will not be null
            
            left = left->next; // move 1
            right= right->next->next; // move 2

            if(left == right){ // they overlap so cycle detected
                left = head;
                while(left!=right){
                    left = left->next; // move 1
                    right= right->next; // move 1
                }
                return left;
            }

        }

        return NULL;
        
    }
    // brute force is using a hashset of nodes, go through 1 then go through other and return intersections O(n)
    // 2 ptrs go through each list and get length then on have 1 ptr for each list and for the longer list skip until starting fro mthe same number
    
    ListNode *getIntersectionNode2(ListNode *headA, ListNode *headB) {
        // get lists length
        int n = 0, m = 0;
        ListNode* left = headA;
        while(left != NULL){
            ++n;
            left= left->next;
        }
        left = headB;
        while(left != NULL){
            ++m;
            left= left->next;
        }

        left = headA;
        ListNode* right = headB;
        // get ptrs to same index
        int skip = n-m;
        if (skip > 0){ // left bigger
            for (int i = 0; i< skip; ++i){
                left= left->next;
            }
        }
        else if (skip < 0){ // right bigger
            for (int i = 0; i< -skip; ++i){
                right= right->next;
            }
        }
        // find intersection
        while (left || right){
            if (left == right){
                return left;
            }
            left = left->next;
            right = right->next;
        }
        return NULL;
        
        
    }
    // the more brillient solution is have 1 ptr go from list a and when it hits null go to list b and keep going, the other ptr is the reverse
    // since they travel the same length they end up at the start of the intersection
    ListNode *getIntersectionNode(ListNode *headA, ListNode *headB) {
        ListNode* left = headA;
        ListNode* right = headB;
        // find intersection
        while (left != right){

            if (left == nullptr){
                left = headB;
                
            }
            else{
                left = left->next;
            }
            if (right == nullptr){
                right = headA;
            }
            else{
                right = right->next;
            }
            
            
        }
        return left;
        
    }

     struct ListNode2 {
      int val;
      ListNode2 *next;
      ListNode2() : val(0), next(nullptr) {}
       ListNode2(int x, ListNode2 *next) : val(x), next(next) {}
  };
    // loop and get length then that gives us the index to remove
    ListNode2* removeNthFromEnd2(ListNode2* head, int n) {
        int len =0;
        auto* tmp = head;
        while(tmp){
            ++len;
            tmp = tmp->next;
        }
        if (len == 1){ // when only 1 return empty
            return NULL;
        }
        int idx = len-n-1; // find node before delete
        if (idx < 0){ // remove head, send 
            return head->next;
        }
        // normal deletion
        // go to prev_node
        tmp = head;
        for(int i = 0; i< idx; ++i){
            tmp = tmp->next;
        }
        auto* old =  tmp->next;
        tmp->next = old->next;
        delete old;
        return head;


    }
    // 2 ptrs, 1 start and 1 start+ n away, then when the front one next is null we use the prev ptr to make the delete
    ListNode2* removeNthFromEnd(ListNode2* head, int n) {
        auto* left = head;
        auto* right = head;

        // make right + n ahead
        for(int i = 0; i< n; ++i){
            right = right->next;
        }
        if (right == nullptr){ // if right is null then return 2nd node and delete head
            auto* old =  head->next;
            delete head;
            return old;
        }
        // go to end
        while(right->next != nullptr){
            left=left->next;
            right=right->next;
        }
        // normal deletion
        auto* old =  left->next;
        left->next = old->next;
        delete old;
        return head;


    }
    // if not O(1) space then make a new linked list and add  to head
    // in place. make a tmp ptr to next, make current node pt to next next, make next node pt to head, make head pt to new node
    ListNode2* reverseList2(ListNode2* head) {
        if (head == nullptr) return nullptr;
        auto* curr = head;

        while (curr->next){ // ends when current node is at end
            auto* tmp_ptr = curr->next; // tmp ptr to next

            curr->next = tmp_ptr->next; // make curr pt to remaining list

            tmp_ptr->next = head; // make next node pt to head
            head = tmp_ptr; // make next node head

        }

        return head;
        
    }
    // go through the list and reverse the pointer directions by using a prev pointer to point at the last iterated node
    ListNode2* reverseList(ListNode2* head) {
        auto* curr = head;
        ListNode2* prev = nullptr; // points to prev node, or think of it like end of list

        while (curr){ // ends when current node is at end
            auto* next = curr->next; // tmp ptr to next

            curr->next = prev; // make curr pt to prev node
            prev = curr; // update prev node to curr node
            curr = next; // increment next node

        }

        return prev;
        
    }
    // loop through list and make deletion, make dummy node so logic is the same
    ListNode* removeElements(ListNode* head, int val) {
        ListNode dummy{0};
        dummy.next = head;

        ListNode* curr = &dummy;

        while( curr->next){ // go to end
            // check if next node is the one to delete. we check next because we need to be on the node before deletion to do it and change ptrs
            if (curr->next->val == val){
                ListNode* to_delete = curr->next; // save ptr to node to delete
                curr->next = to_delete->next; // make current node point to list after deletion
                delete to_delete;

            }
            // need to be else inc and not default because if we have dupe we want to stay at the current node 
            // so we can check the node after the node we deleted, otherwise we double jump onto a node that we did not check
            else{ 
                curr = curr->next; // inc list
            }
            

        }
        return dummy.next;
        
    }
    // keep ptrs at the start of odd and even nodes ie 1,2 then iterateate through list with 2 more ptrs n and c, 
    // at every cur node save next node and make it point to the next next node
    ListNode* oddEvenList2(ListNode* head) {
        // make sure its >2 length
        if (head == nullptr || head->next == nullptr) return head;
        ListNode* curr = head;
        ListNode* even = head->next;
        int count = 1; // need to know what index we are at so when we find the null we apply the right logic

        while( curr->next->next){ // check 2 nodes over
            ListNode* next = curr->next;
            curr->next = next->next; // connect to next next node
            curr = next;
            ++count;
        }
        if (count%2 == 0) { // if found null on an even node that means 
            // copy next node
            ListNode* next = curr->next;
            // make the next node point to the begining of the even sublist
            next->next = even;

            // make the curr node point to null
            curr->next = nullptr;
        }
        else{ // odd then make the curr node point to the even list
            curr->next = even;
        }
        return head;



    }
    // 2 ptr approach, 1 ptr on the odd, 1 on even. at every iteration make the tail point to the next odd/even and then go to it. 
    // at the end make sure the end of even is null and the end of odd is start of even
    ListNode* oddEvenList(ListNode* head) {
        // make sure its >2 length
        if (head == nullptr || head->next == nullptr) return head;
        ListNode* odd_tail = head;

        ListNode* even_head = head->next;
        ListNode* even_tail = head->next;

        //check if current tails are not null and then check if even tail next node is not null to determine end of loop
        // only even tail next because if that exist then odd tail next next exist and even tail next next would be null at worst case
        while(even_tail && even_tail->next){ // dont need to check odd tails because even covers it
            // make the tail go to the next next node. odd must go first, so we dont cut off list
            odd_tail->next = odd_tail->next->next; 
            even_tail->next = even_tail->next->next; 
            

            // go to next even/odd node
            odd_tail = odd_tail->next; 
            even_tail = even_tail->next; 
            
          
        }
         
        // even tail is always null or point to null because of the while cond
        // make odd tail point to even start
        odd_tail->next = even_head;
        return head;
    }
    // brute force way is to make a copy and reverse the node adn then iterate through both and compare O(N) both time and space,
    // could also use a stack instead of reversing
    // reverse half the list then compare from the 2 points
    bool isPalindrome(ListNode* head) {
        if (!head->next) return true;

        ListNode* curr = head;
        // get list length
        int n = 0;
        while(curr){
            ++n;
            curr=curr->next;
        }

        // reverse half the list
        curr = head;
        for(int i = 1; i < n/2; ++i){
            ListNode* new_head = curr->next; // store next node
            curr->next = new_head->next; // make curr node point to remaining list
            new_head->next = head; // make new head point to old head
            head = new_head; // make head ptr to the new head
        }
 
        curr= curr->next; // move past middle
        if (n%2 == 1) {
            curr= curr->next; // move past middle if odd 
        }

        while(curr){
            if (head->val != curr->val){
                return false;
            }
            head = head->next;
            curr= curr->next;
        }
        return true;
    }

    struct ListNode {
        int val;
        ListNode *next;
        ListNode() : val(0), next(nullptr) {}
        ListNode(int x) : val(x), next(nullptr) {}
        ListNode(int x, ListNode *next) : val(x), next(next) {}
    };
    // if O(N) space then make a new list and 2 ptrs and go until each are null
    // if O(1) then 2 dummy nodes, 1 for each list and a r,l, p pointer,p is for the prev l pointer
    ListNode* mergeTwoLists2(ListNode* list1, ListNode* list2) {
        ListNode dl{0,list1};
        
        ListNode* left = list1, *right=list2, *prev=&dl;

        while(left && right){
            if(right->val > left->val){ // if bigger inc left and prev ptr
                //edgecase when left finishes first and we connect list 1 to list 2
                if (!left->next) {
                        left->next = right;
                        break;
                    }
                else{
                    prev = left;
                    left=left->next;
                }
                
            }
            else{ 
                
                ListNode* new_head = right->next; // save next node
                right->next = left; // make right node point to left node
                prev->next = right; // make prev node point to right node
                right = new_head; // update right pointer to new head
                prev = prev->next; // inc prev to be behind left pointer

            }
        }

        return dl.next;
    }

    // if O(1) can make a dummy node and then have 3 ptrs left, right, prev node merged and iterate
    ListNode* mergeTwoLists(ListNode* list1, ListNode* list2) {
        ListNode new_head{0,list1};
        ListNode* left = list1, *right=list2, *prev=&new_head;

        while(left && right){
            if(right->val <= left->val){ // if smaller, move to list
                prev->next = right;
                right = right->next; // inc right list 
            }
            else{ // if smaller, move to list
                prev->next = left;
                left = left->next; // inc list list 
                
            }
            prev = prev->next; // move prev to added node
            
        }
        prev->next = left != nullptr ? left: right; // = left if left is not null else = right

        return new_head.next;
    }
    // a ll version of add 2 numbers. 3 cases 1. normal, 2. when 129+121 with carry on 3 99 + 99. 3 pointers , 1 on each list and a prev node with a dummy node
    ListNode* addTwoNumbers(ListNode* l1, ListNode* l2) {
        ListNode new_head{-1};
        ListNode* left = l1, *right = l2, *prev = &new_head;
        int carry = 0;
        while(left || right){ // loop until both are done
            // if ptr valid get value otherwise 0
            const int left_val = left== nullptr ? 0:left->val;  
            const int right_val = right== nullptr ? 0:right->val; 

            int sum = left_val + right_val + carry; // add with carry
            carry = sum/10; // if greater then 9 make carry 1, rounds down to 1
            sum%=10; // make it a digit
           
            // make prev->next point to a node in a remaining list, theres always one becaue of the while loop
            prev->next = left==nullptr ? right : left; // use when deciding what to make it
            prev->next->val = sum ; // add to list
            prev = prev->next;// go to newest added node
            
            // traverse lists, but only if not null
            if (left) left = left->next; // use when only update if a cond
            if (right) right = right->next;
           
        }
        // carry overhead logic
        if (carry == 1){
            prev->next = new ListNode(1);
        }
       
        return new_head.next;
        
    }
    class Node {
    public:
        int val;
        Node* prev;
        Node* next;
        Node* child;
    };


    // seems straight forward when we keep a stack of next node that we push when we find a node with a child,
    // we pop the stack when we reach a null next, keep going until stack empty and our ptr is null
    //You were considering attaching the previously deferred list to the tail of the remaining list. 
    //The simpler approach is to attach the remaining list directly to the child's tail before descending.
    Node* flatten(Node* head) {
        vector<Node*> vstack;
        Node* curr = head;
        while(curr){
            if(curr->child != nullptr){ //has child
                if (curr->next != nullptr)  vstack.push_back(curr->next);// add next node to stack if its not null
               
                curr->next = curr->child;// make curr node nextptr point to child head node
                curr->child->prev = curr; // make child head node prevptr point to curr node

                curr->child = nullptr; // set to null
            }
            else if(curr->next == nullptr && !vstack.empty()){ // reached end, pop stack and reconnect nodes
                curr->next = vstack.back(); // make curr node nextptr point to popped node

                curr->next->prev = curr; // if not null, make popped node point back to curr node

                vstack.pop_back();// pop stack
            }
            curr = curr->next; // traverse list
        }
        return head;
        
    }
    class Node2 {
    public:
        int val;
        Node2* next;

        Node2() {}

        Node2(int _val) {
            val = _val;
            next = NULL;
        }

        Node2(int _val, Node2* _next) {
            val = _val;
            next = _next;
        }
    };
    // rule every node points to a larger value except for the last which points to the smallest
    // traverse the node until we find the place where the next node is bigger and the curr node is smaller or equal
    Node2* insert(Node2* head, int insertVal) {
        // handle when less then 2 nodes
        if (head == nullptr) { // empty
            auto* new_node = new Node2(insertVal);
            new_node->next = new_node; // point to self
            return new_node;
        }


        auto* curr = head;
        do{
            // case 1 in middle and equal // in between nodes
            // if bigger or equal to curr node and if smaller or equal to next node
            if(curr->val <= insertVal && insertVal <= curr->next->val){ 
                break;
            }
            // Check if we are at largest node
            // case 2 , if we havent returned then the number is either smallest or biggest and both can be inserted at the place
            if(curr->val > curr->next->val) { // this is true when curr is the largest node and it poiints to the smallest
                if (curr->val <= insertVal || insertVal <= curr->next->val) break; // check if node belongs here
                
            }
            curr = curr->next;
        } while(curr != head); // break after a cycle
        curr->next = new Node2(insertVal, curr->next); // make curr node point to new node
        return head;
        
    }
    class Node3 {
    public:
        int val;
        Node3* next;
        Node3* random;
        
        Node3(int _val) {
            val = _val;
            next = NULL;
            random = NULL;
        }
    };
    // need to associate order id, memory 
    // first idea is to use a hashtable of memory address and index and a vector of memory address for random,  loop once and store the 
    Node3* copyRandomList2(Node3* head) {
        // 1. a hashtable that has address and index so we can look up the order based on memory
        // 2. a vector that has the index of the random
        // 3. i need a reverse hashtable of the new linked list so when i go through i look up the index and get the new memory address
        // loop through and add to a hashtable with a key of memory and a val of index order. // can also make the new ll and its reverse hastable
        // i loop again and fill the vector with the index of the random node
        // i loop through the vector and store the memory from the reverse hashtable into new linked list

        unordered_map<Node3*, int> old_hash;
        unordered_map<int, Node3*> reverse_hash;
        vector<int> random_mem;
        Node3 dummy{0};
        auto* old_curr = head, *curr = &dummy;
        // loop 1
        for(int i = 0; old_curr; ++i){
            old_hash[old_curr] = i; // store old hash
            curr->next = new Node3(old_curr->val);// make new node
            reverse_hash[i] = curr->next;// store in reverse hash
            old_curr= old_curr->next; // traverse
            curr = curr->next;
        }
        old_hash[nullptr] = -1; // add null
        // loop 2
        old_curr = head;
        while (old_curr){
            random_mem.push_back(old_hash[old_curr->random]); // store random index
            old_curr= old_curr->next; // traverse
        }

        // loop3
        curr = dummy.next;
        for(int i = 0; curr; ++i){
            curr->random = random_mem[i] == -1 ? nullptr :reverse_hash[random_mem[i]]; // store ptr to random node
            curr= curr->next;
        }
        return dummy.next;

    }

    // need to associate order id, memory 
    // first idea is to use a hashtable of memory address
    Node3* copyRandomList3(Node3* head) {
        // 1. a hashtable that has address of the original and the copy
        // so after we make the copy we go back and we input the random address into the hashable to get the copy version and link the list
        // dont need an intermident when we really need is a mapping from one address to another
        // loop through and add to a hashtable with a key of address of old and address of new copy. 
        // i loop through the list and store the memory from the hashtable into new linked list

        unordered_map<Node3*, Node3*> hash;
        hash[nullptr] = nullptr;
        Node3 dummy{0};
        auto* old_curr = head, *curr = &dummy;
        // loop 1
        while(old_curr){
            
            curr->next = new Node3(old_curr->val);// make new node
            hash[old_curr] = curr->next; // store old hash
            old_curr= old_curr->next; // traverse
            curr = curr->next;
        }
  
        // loop3
        curr = dummy.next;
        old_curr = head;
        while(curr){
            curr->random = hash[old_curr->random]; // store ptr to random node
            curr= curr->next;
            old_curr = old_curr->next;
        }
        return dummy.next;

    }
    // O(1) space 1 loop interweeve the the new nodes into the original list
    // then go again and now at the curr node you make the curr->next->random = curr->random->next
    //  because by interweaving you maintain order of the nodes so the copy node random is the next node from the curr node random
    Node3* copyRandomList(Node3* head) {


        Node3 dummy{0};
        auto* old_curr = head;
        // loop 1 // interweeve the new nodes so we maintain order of the linked list and can get the random ptr easily with no extra space
        while(old_curr){
            auto* tmp = old_curr->next; // store next node
            old_curr->next = new Node3(old_curr->val);// make new node in the next of the curr node
            old_curr->next->next = tmp; // make the new node point to remaining 
            old_curr= tmp; // traverse to next original node
        }
  
        // loop2 update randoms
        old_curr = head;
        while(old_curr){
            // go to copy node and store in random ptr the next node of the original random ptr since its interweeved
            if(old_curr->random) old_curr->next->random = old_curr->random->next;
            old_curr = old_curr->next->next;
        }

        // loop3 interweeve and restore lists
        old_curr = head;
        auto* curr = &dummy;
        while(old_curr){ // loop until last real node
            auto* tmp = old_curr->next->next; // store remaining
            curr->next = old_curr->next; // connect dummy of copy to copy nodes

            old_curr->next = tmp; // reconnect list
            old_curr = old_curr->next;
            curr = curr->next;
            
        }
        
        return dummy.next;

    }
    struct ListNode5 {
        int val;
        ListNode5 *next;
        ListNode5() : val(0), next(nullptr) {}
        ListNode5(int x) : val(x), next(nullptr) {}
        ListNode5(int x, ListNode5 *next) : val(x), next(next) {}
    };
    // loop once and get the length of list and have a pointer at tail
    ListNode5* rotateRight(ListNode5* head, int k) {
        if(head==nullptr) return head;
        // get length of node and leave a pointer to tail
        ListNode5* tail_ptr = head;
        int n = 1;
        while(tail_ptr->next){
            ++n;
            tail_ptr = tail_ptr->next;
        }

        // get correct number of rotations and new head is n-k
        int rotate = k%n; // rotate is between 0 and n-1 so n will never be 0
        if(rotate == 0){
            return head;
        }
        int new_head_id = n - rotate;
        // traverse from head to new head

        ListNode5* curr = head;
        for(int i = 0; i<new_head_id - 1;++i){ // go to prev node before new head
            curr = curr->next;
        }

        // connect tail to head
        tail_ptr->next = head;
        //make the tail node connect to old head and make the node before new head point to null
        ListNode5* new_head = curr->next;
        curr->next = nullptr;
        return new_head;
    }

    class MovingAverage {
    queue<int> data;
    size_t window = 0;
    double sum = 0;
public:
    MovingAverage(int size) : window{size} {
        
    }
    
    double next(int val) {
        // add to queue and avg
        sum += val;
        data.push(val);

        // when size is bigger then to window 
        if(data.size() > window){
            sum-= data.front();
            data.pop();

        }
        return sum/data.size(); // divide by window size
    }
};
    // find the coords of the gates and use them as starting locations.
    // run bfs on each of the gate locations and overwrite the empty room
    // if they have been rewritten before then comapre the room distance to the current step and
    // if its all larger then stop this loop
    //O(m^2*n^2)
    void wallsAndGates2(vector<vector<int>>& rooms) {
        int rows = rooms.size(), cols = rooms[0].size();

        vector<pair<int,int>> gates;
        // find gates
        for(int row =0; row< rows; ++row){
            for(int col = 0; col< cols;++col){
                if(rooms[row][col] == 0){
                    gates.push_back({row,col});
                }
            }
        }
        // up, down, left, right
        array<int,4> vertical{-1, 1, 0,0};
        array<int,4> horizontal {0,0, -1,1};

        // bfs
        for (const auto& gate: gates){
            queue<pair<int,int>> que; // store all nodes which are waiting to be processed
            int step = 1; // distance from root
            que.push(gate); // push root into queue
            
            while(!que.empty()){
                int curr_size = que.size(); // number of nodes in level
                // go through all nodes in a level
                for(int j = 0; j < curr_size; ++j){ 
                    auto curr_node = que.front(); // copy top node
                    que.pop(); // remove from queue

                    // loop through neighbors
                    for(int i = 0; i< vertical.size(); ++i){
                        // next room
                        int new_x = curr_node.first+horizontal[i];
                        int new_y = curr_node.second+vertical[i];
                        // check if its in bounds
                        if(new_x < 0 || new_x>=rows || new_y < 0  || new_y>=cols ) continue;

                        //check if its a valid room
                        if(rooms[new_x][new_y] == 0 || rooms[new_x][new_y] == -1) continue;

                        // only go to paths that we are shorter, otherwise prune
                        if(step < rooms[new_x][new_y]){
                            que.push({new_x,new_y}); // add to queue
                            rooms[new_x][new_y] = step;
                        }
                        

                    }
                }
                
                 ++step; // inc distance from root after a level

            }

        }
        
    }

    // find the coords of the gates and use them as starting locations for bfs.
    // run bfs on each of the gate locations and overwrite the empty room at the same time
    // can get O(mxn) by addign the gates as the first nodes and doing bfs from multiple points
    // because bfs explores in order of steps from root we are guarenteed to be the shortest path
    void wallsAndGates(vector<vector<int>>& rooms) {
        int rows = rooms.size(), cols = rooms[0].size();

        queue<pair<int,int>> que; // store all nodes which are waiting to be processed
        // find gates
        for(int row =0; row< rows; ++row){
            for(int col = 0; col< cols;++col){
                if(rooms[row][col] == 0){
                    que.push({row,col});
                }
            }
        }
        // up, down, left, right
        array<int,4> vertical{-1, 1, 0,0};
        array<int,4> horizontal {0,0, -1,1};
        
        // bfs
  
        int step = 1; // distance from root
            
        while(!que.empty()){
            int curr_size = que.size(); // number of nodes in level
            // go through all nodes in a level
            for(int j = 0; j < curr_size; ++j){ 
                auto curr_node = que.front(); // copy top node
                que.pop(); // remove from queue

                // loop through neighbors to curr node
                for(int i = 0; i< vertical.size(); ++i){
                    // next room
                    int new_x = curr_node.first+horizontal[i];
                    int new_y = curr_node.second+vertical[i];
                    // check if its in bounds
                    if(new_x < 0 || new_x>=rows || new_y < 0  || new_y>=cols ) continue;

                    //check if its a valid room
                    if(rooms[new_x][new_y] == 0 || rooms[new_x][new_y] == -1) continue;

                    // only go to paths that we are shorter, otherwise prune possible paths
                    if(step < rooms[new_x][new_y]){
                        que.push({new_x,new_y}); // add to queue
                        rooms[new_x][new_y] = step;
                    }
                    

                }
            }
            
                ++step; // inc distance from root after a level

        }

    }
    // go through the grid and store a coord to each island piece
    // starting from the back do bfs on each island and store in a global visited set.  if a queue ends then a new island is found
    // go through all the islands  until all have been visited and make sure to remove already visited islands
    int numIslands2(vector<vector<char>>& grid) {

        int rows = grid.size(), cols = grid[0].size();
        int count = 0;
        vector<pair<int,int>> islands;
        for(int row = 0; row< rows;++row){
            for(int col = 0; col< cols;++col){
                if(grid[row][col] == '1'){
                    islands.push_back({row,col});
                }
            }
        }
        vector<vector<bool>> visited(rows, vector<bool>(cols,false)); // 2d bool matrix of visited nodes set 2 false
        // up, down, left, right
        int dr[]{-1,1,0,0};
        int dc[]{0,0,-1,1};
        // go through all islands
        while(!islands.empty()){
            int row = islands.back().first, col = islands.back().second; // store coords
            islands.pop_back(); // remove from vector
            if(visited[row][col]) continue; // select a unique island
            
            visited[row][col] = true;
            queue<pair<int,int>> que;
            que.push({row,col}); // add currently island
    
            //bfs
            while(!que.empty()){
                // int curr_size = que.size();
                // loop through all nodes in level
                // for(int i = 0; i < curr_size; ++i){ // dont need this loop since i dont care fro distance
                    // inside this loop or we wont actually pop the nodes from queue make it take a lot longer
                    auto curr_node = que.front(); // copy top node
                    que.pop(); // remove from queue
                    // curr nodes neighbors
                    for(int j = 0; j < 4; ++j){
                        // get new coord
                        int new_row = curr_node.first+dr[j];
                        int new_col = curr_node.second+dc[j];

                        // check bounds
                        if(new_row < 0 || new_col < 0 || new_row >= rows || new_col >= cols) continue;

                        // check if island and not visited
                        if(grid[new_row][new_col] == '1' && !visited[new_row][new_col]){
                            que.push({new_row,new_col}); // add to que
                            visited[new_row][new_col] = true; // here not above or we ill constantly add duplicates
                        }

                    }
                // }

            }
            ++count;
            
        }

        return count;
    }

    // can get rid of the first loop by doing it as i traverse the grid, saves a lot of memory
    // remove visited array   if a queue ends then a new island is found
    // go through all the islands  until all have been visited and make sure to remove already visited islands
    int numIslands3(vector<vector<char>>& grid) {

        int rows = grid.size(), cols = grid[0].size();
        int count = 0;
        vector<vector<bool>> visited(rows, vector<bool>(cols,false)); // 2d bool matrix of visited nodes set 2 false

        // up, down, left, right
        int dr[]{-1,1,0,0};
        int dc[]{0,0,-1,1};
        for(int row = 0; row< rows;++row){
            for(int col = 0; col< cols;++col){
                // find an unvisited island
                if(grid[row][col] == '1' && !visited[row][col]){
                    // go through all islands                    
                    visited[row][col] = true;
                    queue<pair<int,int>> que;
                    que.push({row,col}); // add currently island
            
                    //bfs
                    while(!que.empty()){
                        // int curr_size = que.size();
                        // loop through all nodes in level
                        // for(int i = 0; i < curr_size; ++i){ // dont need this loop since i dont care fro distance
                        // inside this loop or we wont actually pop the nodes from queue make it take a lot longer
                        auto curr_node = que.front(); // copy top node
                        que.pop(); // remove from queue
                        // curr nodes neighbors
                        for(int j = 0; j < 4; ++j){
                            // get new coord
                            int new_row = curr_node.first+dr[j];
                            int new_col = curr_node.second+dc[j];

                            // check bounds
                            if(new_row < 0 || new_col < 0 || new_row >= rows || new_col >= cols) continue;

                            // check if island and not visited
                            if(grid[new_row][new_col] == '1' && !visited[new_row][new_col]){
                                que.push({new_row,new_col}); // add to que
                                visited[new_row][new_col] = true; // here not above or we ill constantly add duplicates
                            }

                        }
                    // }

                    }
                    ++count;
                }
                else{
                    visited[row][col] = true;
                }
            }
        }


        return count;
    }
    // can get rid of the first loop by doing it as i traverse the grid, saves a lot of memory
    // remove visited array by marking in place if a queue ends then a new island is found
    // go through all the islands  until all have been visited and make sure to remove already visited islands
    int numIslands(vector<vector<char>>& grid) {

        int rows = grid.size(), cols = grid[0].size();
        int count = 0;
        queue<pair<int,int>> que; // outside since its empty everytime the bfs ends
        // up, down, left, right
        int dr[]{-1,1,0,0};
        int dc[]{0,0,-1,1};
        for(int row = 0; row< rows;++row){
            for(int col = 0; col< cols;++col){
                // find an unvisited island
                if(grid[row][col] == '1'){
                    // go through all islands                    
                    que.push({row,col}); // add currently island
                    grid[row][col] = '0'; // change to visited
                    //bfs
                    while(!que.empty()){
                        // int curr_size = que.size();
                        // loop through all nodes in level
                        // for(int i = 0; i < curr_size; ++i){ // dont need this loop since i dont care fro distance
                        // inside this loop or we wont actually pop the nodes from queue make it take a lot longer
                        auto [r, c] = que.front(); // copy top node
                        que.pop(); // remove from queue
                        // curr nodes neighbors
                        for(int j = 0; j < 4; ++j){
                            // get new coord
                            int new_row = r+dr[j];
                            int new_col = c+dc[j];

                            // check bounds
                            if(new_row < 0 || new_col < 0 || new_row >= rows || new_col >= cols) continue;

                            // check if island and not visited
                            if(grid[new_row][new_col] == '1'){
                                // que.push({new_row,new_col}); // add to que
                                que.emplace(new_row,new_col); // better version
                                grid[new_row][new_col] = '0';                            
                            }

                        }
                    // }

                    }
                    ++count;
                }
            }
        }


        return count;
    }
    // seems straight forward, bfs with a for loop for all of the same level, 
    // check if in a hashset, convert string to int then int to vector when evaulating next moves
    int openLock3(vector<string>& deadends, string target) {
        int goal = stoi(target);
        // convert deadends to a hashset of ints
        unordered_set<int> hash;
        hash.reserve(deadends.size());

        for(const auto& deadend: deadends){
            hash.insert(stoi(deadend));
        }

        // edgecase check if init position is a deadend
        if(hash.count(0) > 0) return -1;

        // bfs to explore the possible states
        queue<int> que;
        int steps = 0;
        que.push(0); // store root
        hash.insert(0);
        // possible moves on each lock
        int moves[] = {1,-1};
        vector<int> digits(4,0);
        while(!que.empty()){ // continue while que not empty
            int layer_size = que.size();
    
            // go through all nodes in que currently
            for(int i = 0; i< layer_size;++i){
                int curr = que.front();
                que.pop(); // remove top

                // check if target
                if(curr == goal) {
                    return steps;
                }
                
                // get digits
                int num = curr; // copy curr num
                int count = 3; // last digit

                // makes sure to overwrite previous digits
                while(count!=-1){
                    digits[count] = num%10; // gets last digit //121%10 = 1
                    num/= 10; // removes last digit , rounds down // 121/10 = 12
                    --count;
                }
                //go through all digits
                for(int j = 0;j< 4;++j){
                    for(const auto& move: moves){
                        int tmp_digit = digits[j]; // save a copy of changed digit
                        // modify digits to the next move
                        digits[j] = (digits[j] +move)%10; // loop move
                        if (digits[j] == -1) digits[j] = 9; // if neg go to 9

                        int next_node = 0;
                        // reconstruct number from digits
                        for(const auto& digit: digits){
                            next_node = next_node*10 + digit; 
                        }
                        digits[j] =  tmp_digit; // restore digit vector
                        
                        if(hash.count(next_node) <= 0 ){ // if not in dead ends or seen before
                            hash.insert(next_node); // add to set
                            que.push(next_node);
                        }

                    }
                
                }
            }
            ++steps;
        }

        return -1;

    }
    // remove the hash set with a 10000 array because we have a small set of possible combos
    int openLock2(vector<string>& deadends, string target) {
        int goal = stoi(target);
        // convert deadends to a int array of all possible compo
        bitset<10000> visited; 
        // array<int,10000> fwd_visited{-1}; // store distance from root/ goal
        // array<int,10000> back_visited{-1}; // store distance from root/ goal

        for(const auto& deadend: deadends){
            // visited[stoi(deadend)] = numeric_limits<int>::max(); // fill with a pos number
            visited[stoi(deadend)] = 1; // fill with a pos number
        }

        // edgecase check if init position is a deadend
        if(visited[0] > 0) return -1;

        // bfs to explore the possible states
        queue<int> que;
        int steps = 0;
        que.push(0); // store root
        // que.push(goal);// store goal
        visited[0] = 1;
        // possible moves on each lock
        int moves[] = {1,-1};
        int places[] = {1000, 100,10,1};
        while(!que.empty()){ // continue while que not empty
            int layer_size = que.size();
    
            // go through all nodes in que currently
            for(int i = 0; i< layer_size;++i){
                int curr = que.front();
                que.pop(); // remove top

                // check if target
                if(curr == goal) {
                    return steps;
                }
         
                //go through all digits
                for(int j = 0;j< 4;++j){
                    int digit = (curr/places[j])%10;  // gets digit of current lock 121/10 = 12%10 = 2

                    for(const auto& move: moves){
                        int next_node = 0;
                        // special cases
                        if(digit == 0 && move == -1){
                            next_node = curr +places[j]*9; // 2045 + 900 = 2945

                        }
                        else if(digit == 9 && move == 1){
                            next_node = curr - places[j]*9; // 2945 - 900 = 2945
                        }
                        else{
                            next_node = curr + move*places[j];
                        }
                        if(visited[next_node] == 0){ // if not in dead ends or seen before
                            visited[next_node] = 1; // add to set
                            que.push(next_node);
                        }

                    }
                
                }
            }
            ++steps;
        }

        return -1;

    }
    // a single bfs loop for all current level nodes. 
    // that checks if its a non visited node and returns the node if the node has been visited in the other search
    int expandLayer(queue<int>& que, array<int,10000>&visited, const array<int,10000>& other_visited, const array<int,4> &places, const array<int,2> &moves){
        static constexpr int UNVISITED = -2; // no magic numbers
        int layer_size = que.size();
        // go through all nodes in que currently
        for(int i = 0; i< layer_size;++i){
            int curr = que.front();
            que.pop(); // remove top
  
            //go through all digits
            for(int j = 0;j< 4;++j){
                int digit = (curr/places[j])%10;  // gets digit of current lock 121/10 = 12%10 = 2

                for(const auto& move: moves){
                    int next_node = 0;
                    // special cases
                    if(digit == 0 && move == -1){
                        next_node = curr +places[j]*9; // 2045 + 900 = 2945

                    }
                    else if(digit == 9 && move == 1){
                        next_node = curr - places[j]*9; // 2945 - 900 = 2945
                    }
                    else{
                        next_node = curr + move*places[j];
                    }
                        
                    if(visited[next_node] ==UNVISITED){ // if not in dead ends or seen before
                        visited[next_node] = visited[curr]+1; // add to set
                        que.push(next_node);
                        if(other_visited[next_node] >= 0) {// node been visited in other list, path connected
                            return next_node;
                        }
                        
                    }



                }
            
            }
        }
        return -1;
    }
    // can do bidirectional bfs for faster reuslts
    // remove the hash set with a 10000 array because we have a small set of possible combos
    int openLockbi(vector<string>& deadends, string target) {
        int goal = stoi(target);
        // convert deadends to a int array of all possible compo
        // -1 is deadend, -2 is not found, pos number is distance to start
        static constexpr int UNVISITED = -2; // no magic numbers
        static constexpr int BLOCKED = -1;
        array<int,10000> fwd_visited; // store distance from root
        fwd_visited.fill(UNVISITED);
        array<int,10000> back_visited; // store distance from goal
        back_visited.fill(UNVISITED);

        
        // needs to be distinc or will explore
        for(const auto& deadend: deadends){
            const int node = stoi(deadend);
            fwd_visited[node] = BLOCKED; // fill with a pos number
            back_visited[node] = BLOCKED; // fill with a pos number

        }

        // edgecase check if init position is a deadend
        if(fwd_visited[0] == BLOCKED || back_visited[goal] == BLOCKED) return -1;
        if(goal == 0) return 0;
        // bi directional bfs to explore the possible states
        // 2 visited, 2 ques 
        queue<int> fwd_que,back_que;
        fwd_que.push(0); // store root
        back_que.push(goal);// store goal
        fwd_visited[0] = 0;
        back_visited[goal] = 0;

        // possible moves on each lock
        array<int,2> moves = {1,-1};
        array<int,4> places = {1000, 100,10,1};
        while(!fwd_que.empty() && !back_que.empty()){ // continue while que not empty
            int result;
            if(fwd_que.size() < back_que.size()){ // do the smaller queue first for faster exploration
                result = expandLayer(fwd_que, fwd_visited,back_visited, places,moves);
              
            }
            else{
                result = expandLayer(back_que, back_visited, fwd_visited, places,moves);
            }

            if(result > -1){
                return fwd_visited[result] + back_visited[result]; // distance from start 
            }
        }

        return -1;

    }
    // distance from each lock to the goal state
    int heuristic(int node, int goal, const array<int,4> &places){
        int sum = 0;
        for(int i = 0; i< 4;++i){
            int curr_digit = (node/places[i])%10; // get digit
            int goal_digit = (goal/places[i])%10; // get digit
            int diff = abs(goal_digit - curr_digit);
            sum += min(diff, 10 - diff);
        }
        return sum;
        
    }
    // use astar
    int openLock(vector<string>& deadends, string target) {
        int goal = stoi(target);
        // inf so we override it if found
        static constexpr int UNVISITED = numeric_limits<int>::max(); // no magic numbers
        static constexpr int BLOCKED = -1;
        // convert deadends to a int array of all possible compo
        array<int,10000> g_scores; // store distance from root
        g_scores.fill(UNVISITED);
        for(const auto& deadend: deadends){
            // visited[stoi(deadend)] = numeric_limits<int>::max(); // fill with a pos number
            g_scores[stoi(deadend)] = BLOCKED; // fill with a pos number
        }

        // edgecase check if init position is a deadend
        if(g_scores[0] == BLOCKED) return -1;
        
        // astar to explore the possible states
        // possible moves on each lock
        constexpr array<int,2> moves = {1,-1};
        constexpr array<int,4> places = {1000, 100,10,1};
        // fscore, -gscore, node number 
        // - g cause we want to explore larger g since they are farther from start and should be closer to goal
        using heap_entry = tuple<int,int,int>; // tuple is order by index if ties
        priority_queue<heap_entry, vector<heap_entry>, greater<heap_entry>> min_heap; // greater for min on top
        // each element is a vector
        min_heap.push({heuristic(0, goal, places), 0, 0}); // store root
        g_scores[0] = 0;
        
        while(!min_heap.empty()){ // continue while min_heap not empty
            
                auto [f,neg_g, curr] = min_heap.top();
                min_heap.pop(); // remove top

                // lazy deletion 
                // check if we overwrote the distance to node, 
                // ie the path to this node has been replaced and this heap element is stale
                // int old_f = g_scores[curr] + heuristic(curr, goal, places);
                // if(f > old_f) continue; 

                if(-neg_g != g_scores[curr]) continue; 

                // check if target
                if(curr == goal) {
                    return g_scores[curr];
                }

                
         
                //go through all digits
                for(int j = 0;j< 4;++j){
                    int digit = (curr/places[j])%10;  // gets digit of current lock 121/10 = 12%10 = 2

                    for(const auto& move: moves){
                        int next_node = 0;
                        // special cases
                        if(digit == 0 && move == -1){
                            next_node = curr +places[j]*9; // 2045 + 900 = 2945

                        }
                        else if(digit == 9 && move == 1){
                            next_node = curr - places[j]*9; // 2945 - 900 = 2945
                        }
                        else{
                            next_node = curr + move*places[j];
                        }
                        int new_g_score = g_scores[curr]+1;
                        // compare path distance between 2 routes to the same node
                        // only add if its lower distance
                        // this makes sure that the result is optimal by only exploring better paths
                        if(new_g_score < g_scores[next_node]){ 
                            g_scores[next_node] = new_g_score; // inc distance from root
                            int f = heuristic(next_node, goal, places)+new_g_score; // h+g
                            min_heap.push({f, -new_g_score, next_node}); // store node

                        }

                    }
                
                }
            
        }

        return -1;

    }
