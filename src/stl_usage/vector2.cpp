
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

void print(const vector<int>& vec){
    for (const auto& i : vec){
        cout <<i << endl;
    }
}
int main() {
    //init all 0
    cout << "\nInit" <<endl;
    vector<int> v(5,0);
    print(v);

    // copy
    cout << "\nCopy" <<endl;
    vector<int>vc(v.begin(), v.end());
    print(vc);
    cout << "\nCopy2" <<endl;
    vector<int>vc2(vc);
    print(vc2);

    // length
    cout << "\nlength: " << v.size()<< endl;

    // access 
    cout << "\naccess: " << v[0] << " " << v.at(0)<< endl;

    // modify
    cout << "\nModify" <<endl;
    v[3] = 34;
    print(v);

    // sort
    cout << "\nSort" <<endl;
    sort(v.begin(), v.end());
    print(v);

    //append
    cout << "\nAppend" <<endl;
    v.push_back(1);
    print(v);
    // pop
    cout << "\npop" <<endl;
    v.pop_back();
    print(v);



    return 0;
}
