#include <algorithm>
#include <cmath>
#include <iostream>
#include <memory>
#include <sstream>
#include <stack>
#include <stdexcept>
#include <vector>
#include <cassert>
using namespace std;

// 显式分配并迁移每个元素，便于比较两种增长策略
template<class T> class Array {
    unique_ptr<T[]> data;
    size_t n;
public:
    explicit Array(size_t size):data(make_unique<T[]>(size)),n(size){}
    size_t getSize()const{return n;}
    T& operator[](size_t i){return data[i];}
    void resize(size_t size) {
        auto tmp=make_unique<T[]>(size);
        copy_n(data.get(),min(n,size),tmp.get());
        data=move(tmp); n=size;
    }
};
vector<int> primes(int n,bool twice) {
    Array<int> a(10);
    size_t count=0,moved=0,calls=0;
    for (int i=2;i<=n;++i) {
        bool prime=true;
        for (size_t j=0;j<count && a[j]<=i/a[j];++j)
            if (i%a[j]==0) { prime=false; break; }
        if (!prime) continue;
        if (count==a.getSize()) {
            moved+=count; ++calls; a.resize(twice?count*2:count+10);
        }
        a[count++]=i;
    }
    cout << (twice?"x2 ":"+10") << "  primes=" << count << "  resize=" << calls
         << "  moved=" << moved << "  capacity=" << a.getSize() << '\n';
    return vector<int>(&a[0],&a[0]+count);
}
double postfix(const string& text) {
    stack<double> s;
    istringstream input(text);
    string token;
    while (input>>token) {
        if (token=="+" || token=="-" || token=="*" || token=="/" || token=="^") {
            if (s.size()<2) throw invalid_argument("missing operand");
            double b=s.top(); s.pop();
            double a=s.top(); s.pop();
            if (token=="/" && b==0) throw domain_error("zero divisor");
            s.push(token=="+"?a+b:token=="-"?a-b:token=="*"?a*b:token=="/"?a/b:pow(a,b));
        } else {
            size_t end; double v=stod(token,&end);
            if (end!=token.size()) throw invalid_argument(token);
            s.push(v);
        }
    }
    if (s.size()!=1) throw invalid_argument("wrong number of results");
    return s.top();
}
template<class T> class Stack {
    stack<T> values,mins;
public:
    void push(T x) {
        T m=mins.empty()?x:min(x,mins.top());
        values.push(x); mins.push(m);
    }
    void pop() {
        if (values.empty()) throw underflow_error("pop");
        values.pop(); mins.pop();
    }
    T getMin() const {
        if (mins.empty()) throw underflow_error("getMin");
        return mins.top();
    }
};
int main() {
    int n;
    if (!(cin>>n) || n<2 || n>1000000) return 1;
    auto a=primes(n,true),b=primes(n,false);
    assert(a==b);
    if (n<=200) { for (int x:a) cout << x << ' '; cout << '\n'; }
    cout << "3 5 + 2 ^ = " << postfix("3 5 + 2 ^") << '\n';
    Stack<int> s;
    cout << "min after pushing 5,2,2,8 and popping 3 times:";
    for (int v:{5,2,2,8}) { s.push(v); cout << ' ' << s.getMin(); }
    for (int i=0;i<3;++i) { s.pop(); cout << ' ' << s.getMin(); }
    cout << '\n';
    assert(s.getMin()==5 && postfix("10 3 -")==7);
}
