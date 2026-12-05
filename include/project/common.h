#pragma once
#include <iostream>
#include <vector>


#include <iostream>
#include <vector>
#include <unordered_map>
#include <optional>
#include <cmath>
#include <algorithm>
#include <string>
#include <numeric> // Required for std::accumulate
#include <charconv>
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

  