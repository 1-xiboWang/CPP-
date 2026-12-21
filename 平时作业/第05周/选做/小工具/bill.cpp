// 分账。输入总金额的分数和人数，余下的分从第一人起依次分配，三份相加仍为十元。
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
void bill(istream& in){
    int cents=integer(in,0,1000000000),people=integer(in,1,100);
    for(int i=0;i<people;++i) {
        int pay=cents/people+(i<cents%people);
        if(i) cout<<' ';
        cout<<pay/100<<'.'<<setw(2)<<setfill('0')<<pay%100;
    }
}
int main() {
    try {
        string line;
        getline(cin,line);
        istringstream args(line);
        bill(args);
        cout<<'\n';
    } catch(const invalid_argument& e){cerr<<e.what()<<'\n';return 1;}
}
