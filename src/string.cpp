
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


int main() {
    //init
    string s1 = "fsdf";
    cout << "\nInit " << s1 <<endl;

    // copy
    string s2 = s1;
    cout << "\nCopy 2 is initialized by s1" << endl;

    string s3(s1);
    cout << "\nCopy 3 is initialized by s1" << endl;

    // compare by '=='
    cout << "\nCompare by '=='" << endl;
    cout << "s1 and \"Hello World\": " << (s1 == "fsdf") << endl;
    cout << "s1 and s2: " << (s1 == s2) << endl;
    cout << "s1 and s3: " << (s1 == s3) << endl;

    // compare by 'compare'
    cout << "\nCompared by 'compare':" << endl;
    cout << "s1 and \"Hello World\": " << !s1.compare("fsdf") << endl;
    cout << "s1 and s2: " << !s1.compare(s2) << endl;
    cout << "s1 and s3: " << !s1.compare(s3) << endl;


    // concat
    cout << "\nConcat" << endl;
    s1+= '!';
    cout << "s1 : " << s1 << endl;
    // find
    cout << "\nfind " <<s1.find('f') << endl;
    cout << "\nrfind " <<s1.rfind('f') << endl;

    //substr
    cout << "\nsubstr " << s1.substr(2,3) << endl;



 



    return 0;
}
