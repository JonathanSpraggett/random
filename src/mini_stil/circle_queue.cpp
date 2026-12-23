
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
// todo raii
using namespace std;
    template <typename T>
    class MyCircularQueue {
        // ptrs/ index to head and tail of queue
        size_t head = 0;
        size_t count = 0;
        size_t capacity = 0;
        T* data = nullptr;
    public:
     
        MyCircularQueue() noexcept = default;

        explicit MyCircularQueue(size_t k) : capacity{k}, data{new T[k]} {
             // heap allocate the buffer
        }
        
        ~MyCircularQueue() {
            delete[] data;
        }

        MyCircularQueue(const MyCircularQueue& other) :MyCircularQueue(other.capacity) {

            //copy elements
            for(size_t i = 0; i< other.count; ++i){
                size_t new_tail = (other.head+i)%capacity;
                data[i] = other.data[new_tail];
            }
            count = other.count;
        }

        MyCircularQueue& operator=(const MyCircularQueue& other){
            if(this == &other) return *this;

            MyCircularQueue tmp(other);
            swap_queue(tmp);
            return *this;

        }

        void swap_queue(MyCircularQueue& other) noexcept {
            swap(data, other.data);
            swap(head, other.head);
            swap(count, other.count);
            swap(capacity, other.capacity);

        }
        MyCircularQueue( MyCircularQueue&& other)noexcept :MyCircularQueue() { // 
            
            swap_queue(other);
        }

        MyCircularQueue& operator=( MyCircularQueue&& other)noexcept{
            if(this == &other) return *this;

            MyCircularQueue tmp(move(other));
            swap_queue(tmp);
            return *this;

        }
        bool enQueue(const T& value) {
            if(isFull()) return false; 
            // dont need multiple special case because when count = 0 we insert at head 
            size_t new_tail = (head+count)%capacity  ; // wrap new tail

            data[new_tail] = value;
            ++count;
            return true;
        
        }
        
        bool deQueue() {
            if (isEmpty()){
                return false;
            }
            // no need fir special cases because when count is 0 we insert at head in enqueue
            head = (head+1)%capacity; // wrap new head
            --count;
            return true;
        }
        
        T& Front() {
            if (isEmpty()) throw std::out_of_range("queue is empty");

            return data[head];
            
        }
        
        T& Rear() {
           if (isEmpty())
                throw std::out_of_range("queue is empty");

            return data[(head+count-1)%capacity];
        }
        
        bool isEmpty() const {
            return count == 0;
            
        }
        
        bool isFull() const {            
            return count == capacity;
        }
    };
int main() {
    
    MyCircularQueue<int> a(10);
    a.enQueue(1);
    a.enQueue(2);
    a.enQueue(3);
    a.enQueue(4);
    // int tmp_head = a.head;
    // do{
    //     cout << a.data[tmp_head] << endl;
    //         tmp_head = (tmp_head+1) % a.capacity;
    // } while(tmp_head != (a.head+a.count)%a.capacity); // cant be head or it will go through a lot of bas value
      
    cout << a.Rear() << endl;
    cout << boolalpha <<a.isFull() << endl;
    a.deQueue();
    a.enQueue(4);
        cout << a.Rear() << endl;


    




    return 0;
}
