// 英文缩写。将每个单词首字母转成大写，空输入报错。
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
void initials(istream& in){
    string word,result;
    while(in>>word) {
        char c=word.front();
        require((c>='A' && c<='Z') || (c>='a' && c<='z'));
        result+=c>='a'?char(c-'a'+'A'):c;
    }
    require(!result.empty()); cout<<result;
}
int main() {
    try {
        string line;
        getline(cin,line);
        istringstream args(line);
        initials(args);
        cout<<'\n';
    } catch(const invalid_argument& e){cerr<<e.what()<<'\n';return 1;}
}
