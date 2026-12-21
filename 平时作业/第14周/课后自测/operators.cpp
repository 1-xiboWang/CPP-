#include <iostream>
#include <cstring>
#include <memory>
#include <cassert>
#include <stdexcept>
using namespace std;
namespace member {
struct Complex {
    double r,i;
    Complex operator+(Complex b)const{return {r+b.r,i+b.i};}
    Complex operator-(Complex b)const{return {r-b.r,i-b.i};}
    void display()const{cout<<'('<<r<<", "<<i<<")\n";}
};
}
class Clock {
    int seconds;
public:
    Clock(int h,int m,int s):seconds(h*3600+m*60+s){}
    Clock& operator++(){seconds=(seconds+1)%86400;return *this;}
    Clock operator++(int){Clock old=*this;++*this;return old;}
    void display()const{
        cout<<seconds/3600<<':'<<seconds/60%60<<':'<<seconds%60<<'\n';
    }
};
class Complex {
    double r,i;
public:
    Complex(double re,double im):r(re),i(im){}
    friend Complex operator+(Complex a,Complex b){return {a.r+b.r,a.i+b.i};}
    friend Complex operator-(Complex a,Complex b){return {a.r-b.r,a.i-b.i};}
    friend Complex operator*(Complex a,Complex b){
        return {a.r*b.r-a.i*b.i,a.r*b.i+a.i*b.r};
    }
    friend Complex operator/(Complex a,Complex b){
        double d=b.r*b.r+b.i*b.i;
        if (d==0) throw domain_error("division by zero");
        return {(a.r*b.r+a.i*b.i)/d,(a.i*b.r-a.r*b.i)/d};
    }
    friend ostream& operator<<(ostream& out,Complex a){
        return out<<'('<<a.r<<", "<<a.i<<')';
    }
};
class Text {
    unique_ptr<char[]> buf;
public:
    explicit Text(const char* s):buf(make_unique<char[]>(strlen(s)+1)){strcpy(buf.get(),s);}
    Text(const Text& x):Text(x.buf.get()){}
    Text& operator=(Text x){buf.swap(x.buf);return *this;}
    char& operator[](size_t pos){return buf[pos];}
    const char* str()const{return buf.get();}
};
int main(){
    member::Complex x{5,4},y{2,10};
    (x-y).display();(x+y).display();
    Clock t(23,59,59);
    t.display();(t++).display();(++t).display();
    Complex a(5,4),b(2,10);
    cout<<"friend - and +: "<<a-b<<"  "<<a+b<<'\n';
    cout<<"* and /: "<<a*b<<"  "<<a/b<<'\n';
    // 观察浅拷贝借用的对象已经失效，无须解引用悬空地址。
    weak_ptr<Text> observer;
    {auto owner=make_shared<Text>("hello"); observer=owner;}
    cout<<"owner expired: "<<boolalpha<<observer.expired()<<'\n';
    Text original("hello"),copy("");
    copy=original; copy[0]='H'; original=original;
    cout<<"deep copy: "<<original.str()<<" / "<<copy.str()<<'\n';
    assert(strcmp(original.str(),"hello")==0 && strcmp(copy.str(),"Hello")==0);
}
