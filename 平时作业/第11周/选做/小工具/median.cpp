// 成绩中位数。偶数个成绩时取中间两项平均数，检查是否丢失小数。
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
void median(istream& in){
    vector<int> a;
    while(in>>ws && !in.eof()) a.push_back(integer(in,0,100));
    require(!a.empty());sort(a.begin(),a.end());
    cout<<(a[(a.size()-1)/2]+a[a.size()/2])/2.0;
}
int main() {
    try {
        string line;
        getline(cin,line);
        istringstream args(line);
        median(args);
        cout<<'\n';
    } catch(const invalid_argument& e){cerr<<e.what()<<'\n';return 1;}
}
