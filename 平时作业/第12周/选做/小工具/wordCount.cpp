// 词频统计。按空格拆词，保留大小写，按键排序输出。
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
void wordCount(istream& in){
    map<string,int> counts;
    string word;
    while(in>>word) ++counts[word];
    require(!counts.empty());
    for(auto it=counts.begin();it!=counts.end();++it){
        if(it!=counts.begin()) cout<<' ';
        cout<<it->first<<'='<<it->second;
    }
}
int main() {
    try {
        string line;
        getline(cin,line);
        istringstream args(line);
        wordCount(args);
        cout<<'\n';
    } catch(const invalid_argument& e){cerr<<e.what()<<'\n';return 1;}
}
