// 八位补码。把取值限制为有符号 8 位范围，避免 128 被误读成负数。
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
void bits(istream& in){
    int n=integer(in,-128,127);
    cout<<bitset<8>(static_cast<unsigned char>(n));
}
int main() {
    try {
        string line;
        getline(cin,line);
        istringstream args(line);
        bits(args);
        cout<<'\n';
    } catch(const invalid_argument& e){cerr<<e.what()<<'\n';return 1;}
}
