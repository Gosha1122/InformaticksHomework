#include <iostream>
#include "map.cpp"

using namespace std;

int main()
{
    Map<int, int> mp;
    mp.insert(10, 15);
    mp.insert(11, 16);
    mp.insert(12, 17);
    mp.insert(13, 18);
    mp.insert(14, 19);
    mp.insert(15, 20);
    mp.insert(16, 21);
    mp.insert(17, 22);
    mp.insert(18, 23);
    mp.insert(19, 24);

    cout << mp.get(11) << " " << mp.get(13) << endl;
    cout << "size: " << mp.size() << endl;

    mp.update(11, 99);
    cout << "after update 11: " << mp.get(11) << endl;

    cout << "contains 13: " << mp.contains(13) << endl;
    cout << "contains 999: " << mp.contains(999) << endl;

    mp.erase(10);
    cout << "size after erase: " << mp.size() << endl;

    try {
        cout << mp.get(10) << endl;
    } catch(const exception& e) {
        cout << "caught: " << e.what() << endl;
    }

    mp.clear();
    cout << "size after clear: " << mp.size() << endl;

    mp.insert(1, 2);
    cout << "after reuse: " << mp.get(1) << endl;
}