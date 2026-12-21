// 分数约分。用最大公因数约分，限制分母为正数。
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
void ratio(istream& in){
    int a=integer(in,0,1000000),b=integer(in,1,1000000);
    int g=gcd(a,b);cout<<a/g<<'/'<<b/g;
}
int main() {
    try {
        string line;
        getline(cin,line);
        istringstream args(line);
        ratio(args);
        cout<<'\n';
    } catch(const invalid_argument& e){cerr<<e.what()<<'\n';return 1;}
}
