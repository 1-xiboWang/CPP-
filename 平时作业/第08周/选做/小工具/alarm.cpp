// 闹钟推算。输入时、分、秒和增加的秒数。按一天取余，验证跨午夜。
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
class Clock {
    int seconds;
public:
    Clock(int h,int m,int s):seconds(h*3600+m*60+s){}
    void add(int dt){seconds=(seconds+dt)%86400;}
    void show() const{
        cout<<setfill('0')<<setw(2)<<seconds/3600<<':'<<setw(2)<<seconds/60%60<<':'<<setw(2)<<seconds%60;
    }
};
void alarm(istream& in){
    int h=integer(in,0,23),m=integer(in,0,59),s=integer(in,0,59);
    Clock c(h,m,s); c.add(integer(in,0,8640000)); c.show();
}
int main() {
    try {
        string line;
        getline(cin,line);
        istringstream args(line);
        alarm(args);
        cout<<'\n';
    } catch(const invalid_argument& e){cerr<<e.what()<<'\n';return 1;}
}
