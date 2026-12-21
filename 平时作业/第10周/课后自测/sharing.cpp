#include <iostream>
#include <string>
#include <cassert>
#include <array>
#include "socket_platform.hpp"
using namespace std;
namespace myown::geometry {
    double area(double r){return 3.141592653589793*r*r;}
    double volume(double r){return 4*area(r)*r/3;}
}
namespace {
    int fileCount=0;
    int countCalls(){static int count=0; ++fileCount; return ++count;}
}
class Point {
    int x,y;
public:
    Point(int x,int y):x(x),y(y){}
    friend Point operator+(Point a,Point b){return {a.x+b.x,a.y+b.y};}
    friend ostream& operator<<(ostream& os,const Point& p){return os<<'('<<p.x<<','<<p.y<<')';}
};
class Matrix;
class Vector {
    array<int,2> v;
public:
    Vector(int x,int y):v{x,y}{}
    friend Vector mul(const Matrix&,const Vector&);
    int operator[](size_t i)const{return v.at(i);}
};
class Matrix {
    int m[2][2];
public:
    Matrix(int a,int b,int c,int d):m{{a,b},{c,d}}{}
    friend Vector mul(const Matrix&,const Vector&);
};
Vector mul(const Matrix& a,const Vector& b) {
    auto dot=[&](int i){return a.m[i][0]*b.v[0]+a.m[i][1]*b.v[1];};
    return {dot(0),dot(1)};
}
class String {
    string value;
public:
    explicit String(string s):value(move(s)){}
    size_t size()const{return value.size();}
    const char* c_str() const{return value.c_str();}
    char at(size_t i) const{return value.at(i);}
};
int main(){
    cout<<"area(2)="<<myown::geometry::area(2)<<", volume(2)="<<myown::geometry::volume(2)<<'\n';
    cout<<"calls: "<<countCalls()<<' '<<countCalls()<<", fileCount="<<fileCount<<'\n';
    cout<<"(1,2)+(3,4)="<<(Point(1,2)+Point(3,4))<<'\n';
    auto v=mul(Matrix(1,2,3,4),Vector(5,6));
    cout<<"matrix * vector: "<<v[0]<<' '<<v[1]<<'\n';
    const String s("hello");
    assert(s.size()==5 && s.at(1)=='e' && v[0]==17 && v[1]==39);
    cout<<"const string: "<<s.c_str()<<", length="<<s.size()<<'\n';
}
