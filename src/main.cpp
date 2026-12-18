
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
      
    template <typename T>
    class MyQueue{
        vector<T> queue;
        int head = 0;

        public:

        bool enQueue(const T& val){
            queue.push_back(val);
            return true;

        }

        bool deQueue(){
            if (isEmpty()) return false;
            ++head;
            return true;

        }
        T Front(){
            return queue[head];
        }
        int isEmpty(){
            // size is head - queue.size()
            return (head >= queue.size());
        }
    };
int main() {

    MyQueue<int> q;
    q.enQueue(5);
    q.enQueue(3);
    if (!q.isEmpty()) {
        cout << q.Front() << endl;
    }
    q.deQueue();
    if (!q.isEmpty()) {
        cout << q.Front() << endl;
    }
    q.deQueue();
    if (!q.isEmpty()) {
        cout << q.Front() << endl;
    }
    // ListNode a{1};

    // ListNode aa{2 };
    
    // auto* ans = mergeTwoLists(&a,&aa);
    // string s = "A man, a plan, a canal: Panama";
    // bool ans = isPalindrome(s);

    // cout << "reuslt\n"  << boolalpha<< ans <<endl;





    // vector<int> nums = {1, 1, 1, 2, 2, 3};
    // int k = 2;
    // vector<int>  ans = topKFrequent(nums, k);



    // cout << "reuslt\n" <<endl;

    // for (const auto& i : ans){

    //     cout << i << "\n";
    // }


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
