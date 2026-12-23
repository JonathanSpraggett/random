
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
    template<typename T>
    class MyVector{
        
        size_t tail = 0; // tail index
        size_t array_cap; // random init
        T* data = nullptr; // pointer to data

        public:

        explicit MyVector(size_t cap=100) : array_cap{cap}, data{cap ? new T[cap]: nullptr} { // explicit make sures there no implcict conversions
            
            // heap allocation of data
            

        }

        ~MyVector(){
            delete[] data;
        }
        MyVector(const MyVector& other) : MyVector(other.array_cap){
            for(size_t i = 0; i < other.tail;++i){
                push_back(other.data[i]);
            }

        }
        MyVector& operator=(const MyVector& other){
            if (this == &other) return *this;
            
            MyVector tmp = MyVector(other);
            swap_array(tmp);
            return *this;
        }

        T& operator[](size_t index){
            return data[index];
        }
        void swap_array(MyVector &other){
            swap(data, other.data);
            swap(tail, other.tail);
            swap(array_cap, other.array_cap);
        }

        MyVector(MyVector&& other) noexcept : MyVector(){
            swap_array(other);

        }
        MyVector& operator=(MyVector&& other){
            if (this == &other) return *this;
            
            MyVector tmp = MyVector(move(other));
            swap_array(tmp);
            return *this;
        }

        void check_cap(){
            if(tail >= array_cap) {
                reserve(array_cap*2);
            }
        }
        void push_back(const T& val){
            check_cap();
            data[tail++] = val;

    
        }

        void pop_back(){
            if(tail != 0) {
               --tail; 
            }
        }

        T at(size_t index){
            if(index >=tail){
                throw out_of_range("Invalid index"); 
            }
             return data[index];
        }
        size_t size(){
            return tail;
        }
        size_t capacity(){
            return array_cap;
        }
        void reserve(size_t new_cap){
            if (new_cap <= array_cap) return;
             T* tmp = new T[new_cap];

             
            try { // check for errors during copy
                for (size_t i = 0; i < tail; ++i) {
                    tmp[i] = data[i];
                }
            }
            catch (...) {
                delete[] tmp;
                throw;
            }
            
            T* old_data = data;
            data = tmp;  // when using move on pointers its the same as addressing
            delete[] old_data; // delete old list

            array_cap = new_cap;// updatecap
        }
        void clear(){
            tail = 0;

        }

        bool insert(size_t index, const T& val){
            // shift all values after = 1
             if(index > tail){
                throw out_of_range("Invalid index"); 

             }
             else if(index == tail) {
                 push_back(val);
                 return true;
             }

            check_cap();
            for(size_t i = tail; i > index; --i){ // shift data up
                data[i] = data[i-1];
            }

            data[index] = val;
            ++tail;

            
            return true;
  
        }

        bool erase(size_t index){
            if(index<0 || index >= tail){
                throw out_of_range("Invalid index"); 

             }

            for(size_t i = index; i  < tail-1; ++i){ // shift data down
                data[i] = data[i+1];
            }
            --tail;
            return true;
            
        }
    };
int main() {
    MyVector<int> v(3);

v.push_back(1);
v.push_back(2);
v.insert(0, 0);
v.push_back(3);
    // MyVector<int> a(3);
    // a.push_back(1);
    // a.push_back(2);
    // a.push_back(3);
    // a.push_back(4);
    // a.insert(0,5);
    for(size_t i = 0; i  < v.size(); ++i){ // shift data down
        cout << v[i] << "\n";
    }
         




    return 0;
}
