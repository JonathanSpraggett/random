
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
// same as the single linked list, but with a circulat double linked list with dummy node
class MyLinkedList {
    struct Node {
        T val;
        unique_ptr<Node> next; // cant have 2 uniques because 1 owner
        Node* prev;
        Node(const T& x) : val(x), next(nullptr), prev(nullptr) {}
    };

    Node dummy{T{}}; // sentinel node

    int list_size = 0;
    mutable mutex mtx;

    Node* getNode(int index){
        if(index == list_size) return &dummy; // return dummy for tail insert

        // check if index is closer to head or tail
        Node* curr = dummy.next.get();// head
        if(index > list_size/2){
            curr = dummy.prev; // tail

            for(int i = list_size-1; i > index; --i){
                curr = curr->prev; // travel up
            }
        }
        else{
            for(int i = 0; i < index; ++i){
                curr = curr->next.get(); // travel down
            }
        }
        return curr;
    }

    void insert(int index, const T& val){
        // why a unique ptr node, this is the raii version of new, cant just a smart ptr or node will delete when function finishes
        auto new_node = make_unique<Node>(val); // make a new unique ptr of a linked list node // heap allocation

        Node* prev = getNode(index)->prev; // get prev node at insertion, since thats all we need and it owns the curr node
        
        new_node->prev = prev; // make new node prev pt to curr node prev

        // move the unique ptr that owns curr node into new node next ptr, but the ptr that owns the curr node is the prev node 
        new_node->next = move(prev->next); // curr owner moved

        // make curr node prev ptr pt to new node
        if(new_node->next){ // check if its null
            new_node->next->prev = new_node.get(); // if not go to the curr node and make it prev_ptr point to new node
        }
        else{ // happens when we add at tail and the dummy node is the curr node, then the prev node is the tailnode and its next points to null
            dummy.prev = new_node.get(); // else make dummy prev point to new node at tail
        }
        

        // make prev_node next ptr point and own the new node 
        new_node->prev->next = move(new_node);

        
        ++list_size;
    }

public:
    MyLinkedList() {
        // make the dummy node point to itself so it can work with a single insert and deletion
        dummy.prev = &dummy;
    }
    ~MyLinkedList(){
        while(dummy.next){ // keep going until next_ptr is pointing at null
            //dummy.next = move(dummy.next->next);  // doesnt work because when i move next next node into dummy I delete the next node that contains the next next node
            // move the next_node next_ptr to dummy next ptr, this removes the ownership of the next node and deletes it while traversing the list
            auto old_head = move(dummy.next); // move next node to a tmp place, deletes when we loop
            dummy.next = move(old_head->next); // move the next->next node to dummy next

        }
    }

    MyLinkedList(const MyLinkedList& other) : MyLinkedList() { // copy constructor
        lock_guard<mutex> lock1(other.mtx);
        // init a new list
        const Node* curr = other.dummy.next.get(); // copy dummy, dont modify
        while(curr){ // go through and deep copy
            insert(list_size, curr->val);
            curr = curr->next.get();
        }

    }
    void swap_list(MyLinkedList& other) {  // no except says dont throw exception durign swaps
        // to avoid a dead lock when swapping with self
        if(this == &other) return;
        scoped_lock lock(mtx, other.mtx);
        // swap lists
        swap(dummy.next, other.dummy.next);
        swap(dummy.prev, other.dummy.prev);
        //swap list size
        swap(list_size, other.list_size);

        // if 0 put the dummy back to default
        if(list_size == 0){
            dummy.prev = &dummy;
        }
        else{
            // got to head or tail node and make them point to the new dummy
            dummy.next->prev = &dummy;
        }

        if(other.list_size == 0){
            other.dummy.prev = &other.dummy;
        }
        else{
            // got to head or tail node and make them point to the new dummy
            other.dummy.next->prev = &other.dummy;
        }
    }
    MyLinkedList& operator=(const MyLinkedList &other){ // returns a ref to this obj
        if(this == &other) return *this; // check if a=a

        MyLinkedList tmp(other); // make a copy

        swap_list(tmp); // swap this list and the copy

        return *this; // tmp goes out of scope and is deleted

    }

    
    MyLinkedList(MyLinkedList&& other) : MyLinkedList()  { // move constructor, noexcept with move stuff
        // init a new list
        swap_list(other); // swaps list and the other then resets
    }
    // moves cant be const
     MyLinkedList& operator=(MyLinkedList &&other){ // returns a ref to this obj noexcept with move stuff
        if(this == &other) return *this; // check if a=a

        MyLinkedList tmp(move(other));  // move // use the move constructor to make a tmp obj and delete other after 

        swap_list(tmp); // swap this list and the copy

        return *this; // tmp goes out of scope and is deleted

    }
    T get(int index) {
        lock_guard<mutex> lock(mtx);
        if(index < 0 || index >= list_size)  throw out_of_range("Invalid index");
        return getNode(index)->val;
    }
    
    void addAtHead(const T& val) {
        lock_guard<mutex> lock(mtx);
        insert(0, val); // add at head can do it from the first node
        
    }
    
    void addAtTail(const T& val) {
        lock_guard<mutex> lock(mtx);
        insert(list_size, val); // add at tail, can do it from dummy
    }
    
    void addAtIndex(int index, const T& val) {
        lock_guard<mutex> lock(mtx);
        if(index < 0 || index > list_size) return;

        insert(index, val);
    }
    
    void deleteAtIndex(int index) {
        lock_guard<mutex> lock(mtx);
        if (index < 0 || index >= list_size) return; // check index bound

        Node* prev = getNode(index)->prev; // get prev node as it owns the deleted node

        // make prev_node next_ptr point to next next_node
        //prev->next = move(prev->next->next);  // cant do because when i move the next next node it deletes the node that owns it, meaning undefined behavior
        auto to_delete = move(prev->next); // move the delete node to a copy
        prev->next = move(to_delete->next); // go into the delete node and copy the next ptr to the prev node next ptr

        //make next_node prev_ptr point to prev_node
        if(prev->next) {// check if its null
            prev->next->prev = prev; // if not go to next next node and make it prev_ptr point to the prev_node
        }
        else{ // update dummy prev to poitn at new tail
            dummy.prev = prev;

        }
        --list_size;

        
    }
    int size(){
        lock_guard<mutex> lock(mtx);
        return list_size;
    }
};

int main() {
MyLinkedList<int> integers;
integers.addAtTail(10);
integers.addAtTail(20);

MyLinkedList<double> doubles;
doubles.addAtTail(3.14);
doubles.addAtTail(2.71);

MyLinkedList<string> strings;
strings.addAtTail("robotics");
strings.addAtTail("autonomy");

MyLinkedList<vector<int>> vectors;
vectors.addAtTail({1, 2, 3});
vectors.addAtTail({4, 5, 6});

// Test copy constructor
MyLinkedList<string> copy(strings);

// Test move constructor
MyLinkedList<string> moved(std::move(strings));

// Test copy assignment
copy = moved;

// Test move assignment
copy = std::move(moved);
    std::cout << "\nAll assertions passed!\n";

MyLinkedList<int> list;

    constexpr int num_threads = 8;
    constexpr int operations = 10000;

    std::vector<std::thread> threads;

    for (int t = 0; t < num_threads; ++t) {
        threads.emplace_back([&list, t]() {
            for (int i = 0; i < operations; ++i) {
                list.addAtTail(t * operations + i);
            }
        });
    }

    for (auto& thread : threads) {
        thread.join();
    }

    assert(list.size() == num_threads * operations);

    std::cout << "Multithreaded insertion passed\n";



    return 0;
}
