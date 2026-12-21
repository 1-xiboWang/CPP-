// 取前 K 个数。保留并列项，检查 K 超过输入长度时能否拒绝请求。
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
template<class T> vector<T> topK(vector<T> values,size_t k){
    require(k<=values.size());
    partial_sort(values.begin(),values.begin()+k,values.end(),greater<T>());
    values.resize(k);return values;
}
void rankList(istream& in){
    int k=integer(in,1,1000);
    vector<int> a;
    while(in>>ws && !in.eof()) a.push_back(integer(in,-1000000,1000000));
    auto best=topK(a,k);
    for(int i=0;i<k;++i) cout<<(i?" ":"")<<best[i];
}
int main() {
    try {
        string line;
        getline(cin,line);
        istringstream args(line);
        rankList(args);
        cout<<'\n';
    } catch(const invalid_argument& e){cerr<<e.what()<<'\n';return 1;}
}
