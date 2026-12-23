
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

// same as the single linked list, but with a circulat double linked list with dummy node
class MyLinkedList {
    struct Node {
        int val;
        Node *next, *prev;
        Node(int x) : val(x), next(NULL), prev(NULL) {}
    };

    Node dummy{0}; // sentinel node

    int list_size = 0;

    Node* getNode(int index){
        if(index == list_size) return &dummy; // return dummy for tail insert
        if(index == 0) return dummy.next; // return real head
        if(index == list_size-1) return dummy.prev; // return tail


        // check if index is closer to head or tail
        Node* curr = dummy.next;// head
        if(index > list_size/2){
            curr = dummy.prev; // tail

            for(int i = list_size-1; i > index; --i){
                curr = curr->prev; // travel up
            }
        }
        else{
            for(int i = 0; i < index; ++i){
                curr = curr->next; // travel down
            }
        }
        return curr;
    }
    void insert(int index, int val){

        Node* new_node = new Node(val); // heap allocation

        Node* curr = getNode(index); // get node at insertion

        new_node->prev = curr->prev; // make new node prev pt to curr node prev
        new_node->next = curr; // make new node next pt to curr node

        // make prev_node next ptr pt to new node 
        curr->prev->next = new_node;
        
        
        // make curr node prev ptr pt to new node
        curr->prev = new_node;
        ++list_size;
    }

public:
    MyLinkedList() {
        // make the dummy node point to itself so it can work with a single insert and deletion
        dummy.next = &dummy;
        dummy.prev = &dummy;
    }
    ~MyLinkedList(){
        while(dummy.next != &dummy){ // keep going until next_ptr is pointing at dummy
            Node* to_delete = dummy.next;
            dummy.next = dummy.next->next;
            delete to_delete;
        }
    }

    MyLinkedList(const MyLinkedList& other) : MyLinkedList() { // copy constructor
        // init a new list
        const Node* curr = other.dummy.next; // copy dummy, dont modify
        while(curr != &other.dummy){ // go through and deep copy
            addAtTail(curr->val);
            curr = curr->next;
        }

    }
    void swap_list(MyLinkedList& other) noexcept{  // no except says dont throw exception durign swaps
        // swap lists
        swap(dummy.next, other.dummy.next);
        swap(dummy.prev, other.dummy.prev);
        //swap list size
        swap(list_size, other.list_size);

        // if 0 put the dummy back to default
        if(list_size == 0){
            dummy.next = &dummy;
            dummy.prev = &dummy;
        }
        else{
            // got to head or tail node and make them point to the new dummy
            dummy.next->prev = &dummy;
            dummy.prev->next = &dummy;
        }

        if(other.list_size == 0){
            other.dummy.next = &other.dummy;
            other.dummy.prev = &other.dummy;
        }
        else{
            // got to head or tail node and make them point to the new dummy
            other.dummy.next->prev = &other.dummy;
            other.dummy.prev->next = &other.dummy;
        }
    }
    MyLinkedList& operator=(const MyLinkedList &other){ // returns a ref to this obj
        if(this == &other) return *this; // check if a=a

        MyLinkedList tmp(other); // make a copy

        swap_list(tmp); // swap this list and the copy

        return *this; // tmp goes out of scope and is deleted

    }

    
    MyLinkedList(MyLinkedList&& other) noexcept : MyLinkedList()  { // move constructor, noexcept with move stuff
        // init a new list
        swap_list(other); // swaps list and the other then resets
    }
    // moves cant be const
     MyLinkedList& operator=(MyLinkedList &&other) noexcept{ // returns a ref to this obj noexcept with move stuff
        if(this == &other) return *this; // check if a=a

        MyLinkedList tmp(move(other));  // move // use the move constructor to make a tmp obj and delete other after 

        swap_list(tmp); // swap this list and the copy

        return *this; // tmp goes out of scope and is deleted

    }
    int get(int index) {
        if(index < 0 || index >= list_size) return -1;
        return getNode(index)->val;
    }
    
    void addAtHead(int val) {
        insert(0, val); // add at head can do it from the first node
        
    }
    
    void addAtTail(int val) {
        insert(list_size, val); // add at tail, can do it from dummy
    }
    
    void addAtIndex(int index, int val) {
        if(index < 0 || index > list_size) return;

        insert(index, val);
    }
    
    void deleteAtIndex(int index) {
        if (index < 0 || index >= list_size) return; // check index bound

        Node* curr = getNode(index); // get node to be deleted

        // make prev_node next_ptr point to next_node
        curr->prev->next = curr->next;

        //make next_node prev_ptr point to prev_node
        curr->next->prev = curr->prev;
        delete curr;
        --list_size;

        
    }
};

int main() {

// 1. Default constructor and insertion
    {
        MyLinkedList a;

        assert(a.get(0) == -1);

        a.addAtTail(10);
        a.addAtTail(20);
        a.addAtTail(30);

        assert(a.get(0) == 10);
        assert(a.get(1) == 20);
        assert(a.get(2) == 30);

        std::cout << "Default constructor: PASS\n";
    }

    // 2. Copy constructor
    {
        MyLinkedList a;
        a.addAtTail(10);
        a.addAtTail(20);

        MyLinkedList b(a);

        assert(b.get(0) == 10);
        assert(b.get(1) == 20);

        // Verify deep copy
        b.deleteAtIndex(0);
        b.addAtTail(30);

        assert(a.get(0) == 10);
        assert(a.get(1) == 20);

        assert(b.get(0) == 20);
        assert(b.get(1) == 30);

        std::cout << "Copy constructor: PASS\n";
    }

    // 3. Copy assignment
    {
        MyLinkedList a;
        a.addAtTail(10);
        a.addAtTail(20);

        MyLinkedList b;
        b.addAtTail(100);
        b.addAtTail(200);
        b.addAtTail(300);

        b = a;

        assert(b.get(0) == 10);
        assert(b.get(1) == 20);
        assert(b.get(2) == -1);

        // Verify deep copy
        b.deleteAtIndex(0);

        assert(a.get(0) == 10);
        assert(b.get(0) == 20);

        std::cout << "Copy assignment: PASS\n";
    }

    // 4. Move constructor
    {
        MyLinkedList a;
        a.addAtTail(10);
        a.addAtTail(20);

        MyLinkedList b(std::move(a));

        assert(b.get(0) == 10);
        assert(b.get(1) == 20);

        // Verify source is empty
        assert(a.get(0) == -1);

        // Verify source can still be used
        a.addAtTail(100);

        assert(a.get(0) == 100);
        assert(b.get(0) == 10);

        std::cout << "Move constructor: PASS\n";
    }

    // 5. Move assignment
    {
        MyLinkedList a;
        a.addAtTail(10);
        a.addAtTail(20);

        MyLinkedList b;
        b.addAtTail(100);
        b.addAtTail(200);
        b.addAtTail(300);

        b = std::move(a);

        assert(b.get(0) == 10);
        assert(b.get(1) == 20);
        assert(b.get(2) == -1);

        assert(a.get(0) == -1);

        // Verify source can still be used
        a.addAtTail(500);

        assert(a.get(0) == 500);
        assert(b.get(0) == 10);

        std::cout << "Move assignment: PASS\n";
    }

    // 6. Destructor
    {
        MyLinkedList a;

        for (int i = 0; i < 10000; ++i) {
            a.addAtTail(i);
        }

    } // Destructor automatically called here

    std::cout << "Destructor completed\n";

    // 7. Self-copy assignment
    {
        MyLinkedList a;
        a.addAtTail(10);
        a.addAtTail(20);

        a = a;

        assert(a.get(0) == 10);
        assert(a.get(1) == 20);

        std::cout << "Self-copy assignment: PASS\n";
    }

    // 8. Self-move assignment
    {
        MyLinkedList a;
        a.addAtTail(10);
        a.addAtTail(20);

        a = std::move(a);

        assert(a.get(0) == 10);
        assert(a.get(1) == 20);

        std::cout << "Self-move assignment: PASS\n";
    }

    // 9. Copy constructor with empty list
    {
        MyLinkedList a;
        MyLinkedList b(a);

        assert(a.get(0) == -1);
        assert(b.get(0) == -1);

        a.addAtTail(10);
        b.addAtTail(20);

        assert(a.get(0) == 10);
        assert(b.get(0) == 20);

        std::cout << "Empty copy constructor: PASS\n";
    }

    // 10. Move constructor with empty list
    {
        MyLinkedList a;
        MyLinkedList b(std::move(a));

        assert(a.get(0) == -1);
        assert(b.get(0) == -1);

        a.addAtTail(10);
        b.addAtTail(20);

        assert(a.get(0) == 10);
        assert(b.get(0) == 20);

        std::cout << "Empty move constructor: PASS\n";
    }

    // 11. Copy assignment from empty list
    {
        MyLinkedList a;

        MyLinkedList b;
        b.addAtTail(10);
        b.addAtTail(20);

        b = a;

        assert(b.get(0) == -1);

        b.addAtTail(30);

        assert(b.get(0) == 30);
        assert(a.get(0) == -1);

        std::cout << "Empty copy assignment: PASS\n";
    }

    // 12. Move assignment from empty list
    {
        MyLinkedList a;

        MyLinkedList b;
        b.addAtTail(10);
        b.addAtTail(20);

        b = std::move(a);

        assert(b.get(0) == -1);
        assert(a.get(0) == -1);

        a.addAtTail(30);
        b.addAtTail(40);

        assert(a.get(0) == 30);
        assert(b.get(0) == 40);

        std::cout << "Empty move assignment: PASS\n";
    }

    // 13. Copy assignment to empty list
    {
        MyLinkedList a;
        a.addAtTail(10);

        MyLinkedList b;

        b = a;

        assert(b.get(0) == 10);

        b.addAtTail(20);

        assert(a.get(1) == -1);
        assert(b.get(1) == 20);

        std::cout << "Copy assignment to empty: PASS\n";
    }

    // 14. Move assignment to empty list
    {
        MyLinkedList a;
        a.addAtTail(10);

        MyLinkedList b;

        b = std::move(a);

        assert(a.get(0) == -1);
        assert(b.get(0) == 10);

        a.addAtTail(20);
        b.addAtTail(30);

        assert(a.get(0) == 20);
        assert(b.get(1) == 30);

        std::cout << "Move assignment to empty: PASS\n";
    }

    std::cout << "\nAll assertions passed!\n";
  




    return 0;
}
