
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

using namespace std;


    struct SingleLinkedListNode{
        int val;
        SingleLinkedListNode *next;
        SingleLinkedListNode(int x) : val(x), next(nullptr){}; // constructor to initialize the linked list with a member init list
        
    };
    // struct for linked list, keep it simple. class has points to linked list and functions to manipulate it
    // could use a doulbe linked list and when traversing could speed up by starting from the closer end
    class MyLinkedList {
        SingleLinkedListNode dummy{0};
        SingleLinkedListNode* tail_ptr = &dummy;

        int list_size = 0;
        

        SingleLinkedListNode* getNode(int index) {
            if (index == -1) return &dummy;// return dummy node
            if (index == list_size-1) return tail_ptr;

            

            SingleLinkedListNode* tmp_ptr = dummy.next; // start at real head
            for(int i = 0; i < index; ++i){
                tmp_ptr = tmp_ptr->next;
            }
            return tmp_ptr;
        }
    public:
        MyLinkedList()  {
            
        }
        // copy constructor, without it will be a shallow copy and the copy linked list will point to the original linked list memory addresses
        MyLinkedList(const MyLinkedList& other) : MyLinkedList() { // : MyLinkedList() calls the existing default constructor
            const SingleLinkedListNode* tmp_ptr = other.dummy.next; // dont modify
            while(tmp_ptr != nullptr){ // start from dummy, add other list head to current linked list
                addAtTail(tmp_ptr->val);
                tmp_ptr = tmp_ptr->next; // go to next node
            }

            
        }
        ~MyLinkedList()  { // deconstructor delete all nodes
            while(dummy.next != nullptr){ // from dummy node
                SingleLinkedListNode* old_head = dummy.next; // copy old head node location
                dummy.next = old_head->next; // copy the new head location( 2nd element in list) to the dummy node ptr

                delete old_head; 

            }
        }
        // MyLinkedList& operator=(const MyLinkedList&) = delete; // this disables copy constructors
        // when b=a it makes sure not to delete itself, delete the current list, and copy the new one

        MyLinkedList& operator=(const MyLinkedList& other)  {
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
        
        int get(int index) {
            if(index >= list_size){
                return -1;
            }
            auto tmp_ptr = getNode(index);
        
            return tmp_ptr->val;
            
        }
        
        void addAtHead(int val) {
            // this allocates on the stack, and when the function finishes it gets deleted, but head_ptr still points at the memory location
            // the next node that declares it uses the exact same memory address. it does not copy.
            addAtIndex(0, val);        
        }

        // check if list empty, init tail and headptrs
        // else go to tailpir, access node and update the ptr 
        void addAtTail(int val) {
            addAtIndex(list_size, val);
        }
        
        void addAtIndex(int index, int val) {
            if(index > list_size){ // if index is greater then list size, do nothing
                return;
            }

            // this allocates on the stack, and when the function finishes it gets deleted, but head_ptr still points at the memory location
            // the next node that declares it uses the exact same memory address. it does not copy.
            // SingleLinkedListNode new_node(val); 
            SingleLinkedListNode* new_node = new SingleLinkedListNode(val); //init new node
            // new allocates memory dynamically and returns a pointer to the new object
            // the ptr still gets destroyed at the end of scope, but the object does not


            // can combine head and middle because the dummy node makes the insertion logic the same due to always having a previous nodes
            // also if the list is empty we just write null more then once
            // can combine tail because of the null switching
            
            auto prev_node = getNode( index-1);// got to node before insertion

            // make new node ptr at where the dummy node is pointing, ie the old head
            // since its initally null, dont need a special case

            // make the new node ptr at the prev node's next node
            new_node->next =  prev_node->next; // new head ptr at old head // or new node ptr to null  when prev_node is tail
            // up date prev_node to ptr at new node
            prev_node->next = new_node;
            
            if (index == list_size){ // want to insert at end
                tail_ptr = new_node; // update tail ptr
            }

            ++list_size;
        }
        
        void deleteAtIndex(int index) {
            if(index >= list_size){ // check if its valid
                return;
            }
            auto prev_node = getNode(index-1);// got to node before delete

            SingleLinkedListNode* delete_node = prev_node->next; // copy desired node location

            prev_node->next = delete_node->next; // make the prev_node point at the delet_node ptr // connect the remainign ds to the prev node

            if (delete_node == tail_ptr){ // if deletign last node update tail_ptr
                tail_ptr = prev_node;
            }
            
            delete delete_node; // delete node
                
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
