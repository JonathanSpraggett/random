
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

    
    template <typename T> // makes a generic template that gets filled in at compile time // it acts as a placeholder
    // struct for linked list, keep it simple. class has points to linked list and functions to manipulate it
    // could use a doulbe linked list and when traversing could speed up by starting from the closer end
    class MyLinkedList {
        struct Node{
            T val;
            unique_ptr<Node> next; // smart pointer, 1 owener
            Node(const T& x) : val(x), next(nullptr){}; // constructor to initialize the linked list with a member init list
            // change to const cause T could be an object and we should have it by ref
        };

        // using Node = SingleLinkedListNode<T>;  // like a typedef, use using to make a shortcut called ndoe that represents the smae thing
        Node dummy{T{}}; // T{} default constructor for generic type T
        Node* tail_ptr = &dummy; // stays, only for traversal

        int list_size = 0;
        // mutable allos the mutex to be modified in const member functions,  only 1 thread can read, useful for storign results of a faste calculations
        mutable mutex mtx; // will only allow one thread to acess the resources, 
        // but can lead to issue if the thread crashes then the mutex is never unlocked and no thread can access resource

        
        

        Node* getNode(int index) {
            if (index == -1) return &dummy;// return dummy node
            if (index == list_size-1) return tail_ptr;

            

            auto* tmp_ptr = dummy.next.get(); // start at real head
            for(int i = 0; i < index; ++i){
                tmp_ptr = tmp_ptr->next.get();
            }
            return tmp_ptr;
        }
        void insert(int index, const T& val){
            // this allocates on the stack, and when the function finishes it gets deleted, but head_ptr still points at the memory location
            // the next node that declares it uses the exact same memory address. it does not copy.
            // SingleLinkedListNode new_node(val); 
            // SingleLinkedListNode* new_node = new SingleLinkedListNode(val); //init new node
            
            auto new_node = make_unique<Node>(val); // make a new unique ptr of a linked list node
            // new allocates memory dynamically and returns a pointer to the new object
            // the ptr still gets destroyed at the end of scope, but the object does not


            // can combine head and middle because the dummy node makes the insertion logic the same due to always having a previous nodes
            // also if the list is empty we just write null more then once
            // can combine tail because of the null switching
            
            // auto* is more readable to users
            auto* prev_node = getNode( index-1);// got to node before insertion

            // make new node ptr at where the dummy node is pointing, ie the old head
            // since its initally null, dont need a special case

            // make the new node ptr at the prev node's next node
            // move prev ptr to new node ptr dont copy address, we move them. move the ptr from prev node next to the new node next. 
            // ie move the remaining list from prev_node to new node
            new_node->next =  move(prev_node->next); // new head ptr at old head // or new node ptr to null  when prev_node is tail
            
            // tail updates early because after the move new_node is null
            if (index == list_size){ // want to insert at end
                tail_ptr = new_node.get(); // update tail ptr
            }
            // up date prev_node to ptr at new node
            prev_node->next = move(new_node); // moves the ptr to the new node to prev node next
            ++list_size;
        
        }
    public:
        MyLinkedList()  {
            
        }
        // copy constructor, without it will be a shallow copy and the copy linked list will point to the original linked list memory addresses
        MyLinkedList(const MyLinkedList& other) : MyLinkedList() { // : MyLinkedList() calls the existing default constructor
            scoped_lock lock(mtx, other.mtx);
            const auto* tmp_ptr = other.dummy.next.get(); // dont modify

            while(tmp_ptr != nullptr){ // start from dummy, add other list head to current linked list
                insert(list_size, tmp_ptr->val); // this will call lock for this node
                tmp_ptr = tmp_ptr->next.get(); // go to next node
            }

            
        }
        // could do since when dummy goes out of scope it deallocates everything but becomes recersive as we delete each node in order
        // ~MyLinkedList() = default; 
        ~MyLinkedList()  { // deconstructor delete all nodes
            lock_guard<mutex> lock(mtx);
            while(dummy.next){ // from dummy node
                auto old_head = move(dummy.next); // move old head node ptr
                dummy.next = move(old_head->next); // move the new head location( 2nd element in list) to the dummy node ptr

            }
        }
        // MyLinkedList& operator=(const MyLinkedList&) = delete; // this disables copy constructors
        // when b=a it makes sure not to delete itself, delete the current list, and copy the new one

        MyLinkedList& operator=(const MyLinkedList& other)  { // dont need to change to MyLinkedList<T> because MyLinkedList is the same 
            // make sure not to delete itself
            if(this == &other){ // this is a ptr to the object that caled the function, ie a ptr to itself
                return *this; // essentially return itself.
            } 

            // by using copy and swap we can resuse copy constructor and destructor and limit duplicate logic
            // also if we run out of memory while allocating we dont loose the original linked list

            // use copy constructor to create a tempory object
            MyLinkedList tmp(other); 

            swap_list(tmp); // swap the tmp object and the current object

            return *this; // return it self
        }

        // shorter version
        // MyLinkedList& operator=(MyLinkedList other)  {
        //     // when we pass in directly, c++ automatacially allocates the copy constructor to create a new other object
        //     // after the function ends the destructor takes the other object and deallocates
        //     swap_list(other); 

        //     return *this; // return it self
        // }

        void swap_list(MyLinkedList& other) noexcept { // no except says dont throw exception
            if(this == &other){ // this is a ptr to the object that caled the function, ie a ptr to itself
                return; // essentially return itself.
            } 
            scoped_lock lock(mtx, other.mtx); // uses a deadlock avoidance alg when aquirign multiple mutexes
            swap(dummy.next, other.dummy.next);
            swap(tail_ptr, other.tail_ptr);
            swap(list_size, other.list_size);

            // need these 2 ifs so that if the list is empty we keep the tail_ptr pointing at this class dummy node
            if(list_size == 0){
                tail_ptr = &dummy;
            }

            if(other.list_size == 0){
                other.tail_ptr = &other.dummy;
            }

        }
        // move constructor c = move(a)  // copy memory address from other list to this list and reset the other list
        MyLinkedList(MyLinkedList&& other) noexcept : MyLinkedList(){ // && is the rvalue a tempory object allowed for moving objects that delete them selfs
            // the : creates an empty linkedlist here
            
            // // if no swap
            // dummy.next = other.dummy.next; // ptr to list
            // list_size = other.list_size; // get list size
            // if(list_size > 0){ // if not empty set tail_ptr to the list tail, else keep it pointing at the dummy node
            //     tail_ptr = other.tail_ptr;
            // }

            // //reset original linked list
            // other.list_size = 0;
            // other.dummy.next = nullptr;
            // other.tail_ptr = &other.dummy;


            // does all of the above automatically
            swap_list(other); // swap between other and a new empty object
        }

        // move assignment, when both linked list exist
        MyLinkedList& operator=(MyLinkedList&& other) noexcept  {
            if(this == &other) return *this; // check if self

            // MyLinkedList tmp(other); // copies
            MyLinkedList tmp(move(other)); // move // use the move constructor to make a tmp obj and delete other after 

            swap_list(tmp); // swap the current list and the tmp list

            return *this; // tmp list is deleted out of scope.
        }
        T get(int index) { // now we return a copy because if the returned node gets deleted we will return garbage.
            //  this happens because the lock is out of scope after returning the ref. 
            // large copy take time but will be thread safe.
            lock_guard<mutex> lock(mtx);
            if(index < 0 || index >= list_size){
                throw out_of_range("Invalid index");
            }
            return getNode(index)->val;
            
        }
        
        void addAtHead(const T& val) {
            lock_guard<mutex> lock(mtx);
            // this allocates on the stack, and when the function finishes it gets deleted, but head_ptr still points at the memory location
            // the next node that declares it uses the exact same memory address. it does not copy.
            insert(0, val);        
        }

        // check if list empty, init tail and headptrs
        // else go to tailpir, access node and update the ptr 
        void addAtTail(const T& val) {
            lock_guard<mutex> lock(mtx);
            insert(list_size, val);
        }
        
        void addAtIndex(int index, const T& val) {
            lock_guard<mutex> lock(mtx);
            if(index > list_size){ // if index is greater then list size, do nothing
                return;
            }
            insert(index, val);
        }
        
        void deleteAtIndex(int index) {
            lock_guard<mutex> lock(mtx); // use lock guard, same as unique ptrs and uses raii to destruct the mutex when out of bounds or an exception

            if(index >= list_size){ // check if its valid
                return;
            }
            auto* prev_node = getNode(index-1);// got to node before delete

            auto delete_node = move(prev_node->next); // move desired node location to delete node

            prev_node->next = move(delete_node->next); // make the prev_node point at the delet_node ptr // connect the remainign ds to the prev node

            if (delete_node.get() == tail_ptr){ // if deletign last node update tail_ptr
                tail_ptr = prev_node;
            }
            
            // remove delete
            --list_size;

        }
        void print(){
            lock_guard<mutex> lock(mtx);
            const auto* tmp = dummy.next.get();
            while(tmp != nullptr){ // from dummy node
                cout << tmp->val << " " ;
                tmp = tmp->next.get(); 

            }
            cout << endl;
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
