// RGB 转色号。每个颜色分量必须在 0 到 255 之间，低位补零。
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
void rgb(istream& in){
    struct RGB{int r,g,b;};
    RGB c{integer(in,0,255),integer(in,0,255),integer(in,0,255)};
    cout<<'#'<<hex<<uppercase<<setfill('0')<<setw(2)<<c.r<<setw(2)<<c.g<<setw(2)<<c.b;
}
int main() {
    try {
        string line;
        getline(cin,line);
        istringstream args(line);
        rgb(args);
        cout<<'\n';
    } catch(const invalid_argument& e){cerr<<e.what()<<'\n';return 1;}
}
