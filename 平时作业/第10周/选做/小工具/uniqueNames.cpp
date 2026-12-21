// 名单去重。用集合判断重复，按首次出现的顺序输出。
#include <algorithm>
#include <array>
#include <bitset>
#include <cmath>
#include <functional>
#include <iomanip>
#include <iostream>
#include <limits>
#include <map>
#include <numeric>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>
using namespace std;

void require(bool valid){ if(!valid) throw invalid_argument("invalid input"); }
int integer(istream& in,int low,int high){
    int n;
    require(bool(in>>n) && n>=low && n<=high);
    return n;
}
void uniqueNames(istream& in){
    set<string> seen;
    string s;
    while(in>>s) {
        if(seen.insert(s).second) {
            if(seen.size()>1) cout<<' ';
            cout<<s;
        }
    }
    require(!seen.empty());
}
int main() {
    try {
        string line;
        getline(cin,line);
        istringstream args(line);
        uniqueNames(args);
        cout<<'\n';
    } catch(const invalid_argument& e){cerr<<e.what()<<'\n';return 1;}
}
