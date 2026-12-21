// 票价计算。示例规则为学生半价，奇数分向上取整。票价单位为分。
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
struct Ticket {
    virtual int price(int full) const=0;
    virtual ~Ticket()=default;
};
struct Regular: Ticket { int price(int f)const override{return f;} };
struct Student: Ticket { int price(int f)const override{return (f+1)/2;} };
void fare(istream& in){
    string kind;in>>kind;
    require(kind=="student" || kind=="regular");
    Regular r;Student s;
    const Ticket& t=kind=="student"?static_cast<const Ticket&>(s):r;
    cout<<t.price(integer(in,0,1000000));
}
int main() {
    try {
        string line;
        getline(cin,line);
        istringstream args(line);
        fare(args);
        cout<<'\n';
    } catch(const invalid_argument& e){cerr<<e.what()<<'\n';return 1;}
}
