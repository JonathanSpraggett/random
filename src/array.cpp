#include<array>
#include<iostream>
#include<vector>
using namespace std;

void print_array(const array<int,6>& arr, const int& len){
    for (int i = 0; i< len; ++i){
        cout <<arr[i] << endl;

    }
}


int main() {
  
    //  array
    array<int, 4> test_array = {1,2,3,4};
    vector<int> test_vector = {1,2,3,4};
    test_vector.reserve(90);
    //access 
    cout << test_array[2] << " " << test_vector[2]<< endl;
    // length and capacity
    cout << test_array.size() <<   " " << test_vector.size()  << " "<< test_vector.capacity()<<endl;

    //insertion
    //end: insert at end and increase length counter
    cout << "\ninsert end" <<endl;
    array<int, 6> t_arr;
    int length = 0;
    for (int i = 0; i< 3; ++i){
        t_arr[i] = i;
        ++length;
    }
    print_array(t_arr, length);

    //front: shift all values down 1 and then insert at 0 and increase length
    cout << "\ninsert front" <<endl;
    for (int i = length-1; i>= 0; --i){
        t_arr[i+1] = t_arr[i];
        
    }
    t_arr[0] = 20;
    ++length;
    print_array(t_arr, length);

    // middle: shift all values after desired index down then insert at index and inc length
    cout << "\ninsert middle" <<endl;
    int index_to_insert = 2;
    for (int i = length-1; i>= index_to_insert; --i){
        t_arr[i+1] = t_arr[i];
        
    }
    t_arr[2] = 100;
    ++length;
    print_array(t_arr, length);

    
    //Deletion
    //end: decrease length counter

    cout << "\nDelete end" <<endl;
    --length;
    print_array(t_arr, length);

    //front: shift all values up 1 and dec length
    cout << "\ndelete front" <<endl;
    for (int i = 1; i < length; ++i){
        t_arr[i-1] = t_arr[i];
        
    }
    --length;
    print_array(t_arr, length);

    // middle: shift all values after desired index up then dec length
    cout << "\ndelete middle" <<endl;
    int idx_to_delete = 2;
    for (int i = idx_to_delete; i< length; ++i){
        t_arr[i-1] = t_arr[i];
        
    }
    --length;
    print_array(t_arr, length);

    // search
    cout << "\nnew_array" <<endl;
    for (int i = length; i< 6; ++i){
        t_arr[i] = i;
        ++length;
    }
    print_array(t_arr, length);

    cout << "\nLinear Search" <<endl;
    int val_to_find = 30;
    bool found = false;
    if (length == 0 || t_arr.empty()){
        cout << "Invalid array" <<endl;
    }
    else{
        for (int i = 0; i < length; ++i){
            if (t_arr[i] == val_to_find){
                cout << "Found at index " << i <<endl;
                found = true;
                break;
            }
        }
        if (!found){
            cout << "Not found "<<endl;
        }
        
    }
    

    return 0;
}
