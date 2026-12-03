#include <iostream>
#include <string>
#include <vector>
#include <utility>
#include "map.cpp"

using namespace std;

int main()
{
    Map<string, int> mp;
    string str;
    getline(cin, str);
    int index = 0;
    int n = str.size();
    for(int i = 0; i <= n; i++){
        if(i == n || str[i] == ' '){
            if(i > index){
                string substr = str.substr(index, i - index);
                mp.add(substr, 1);
            }
            index = i + 1;
        }
    }
    vector<pair<string, int>> all = mp.getAll();
    for(auto& b: all){
        cout << b.first << ": " << b.second << endl;
    }

    return 0;
}