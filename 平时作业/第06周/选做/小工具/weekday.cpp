// 年内序号。计算日期是当年第几天，另测 1900 年不能有 2 月 29 日。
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
void weekday(istream& in){
    int y=integer(in,1,9999),m=integer(in,1,12);
    int days[]={31,28,31,30,31,30,31,31,30,31,30,31};
    if(y%400==0 || (y%4==0 && y%100!=0)) ++days[1];
    int d=integer(in,1,days[m-1]);
    cout<<accumulate(days,days+m-1,d);
}
int main() {
    try {
        string line;
        getline(cin,line);
        istringstream args(line);
        weekday(args);
        cout<<'\n';
    } catch(const invalid_argument& e){cerr<<e.what()<<'\n';return 1;}
}
