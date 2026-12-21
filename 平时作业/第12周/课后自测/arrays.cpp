#include <algorithm>
#include <cassert>
#include <iostream>
#include <memory>
#include <numeric>
#include <stdexcept>
#include <string>
#include <vector>
using namespace std;

struct Point { int x=0,y=0; };
int maxOf(const int a[],int n){
    if (!a || n<=0) throw invalid_argument("empty array");
    return *max_element(a,a+n);
}
template<size_t R,size_t C>
int rowSum(const int (&a)[R][C],size_t row){
    if (row>=R) throw out_of_range("row");
    return accumulate(a[row],a[row]+C,0);
}
int rowSum(const vector<vector<int>>& a,size_t row){
    const auto& r=a.at(row);
    return accumulate(r.begin(),r.end(),0);
}
size_t myStrlen(const char* s){
    if (!s) throw invalid_argument("null string");
    const char* end=s;
    while (*end) ++end;
    return end-s;
}
bool asc(int a,int b){return a<b;}
bool desc(int a,int b){return b<a;}
void sort(int* a,int n,bool(*cmp)(int,int)){
    std::sort(a,a+n,cmp);
}
class ArrayOfPoints {
    size_t n;
    unique_ptr<Point[]> pts;
public:
    explicit ArrayOfPoints(size_t n):n(n),pts(make_unique<Point[]>(n)){}
    ArrayOfPoints(const ArrayOfPoints& p):ArrayOfPoints(p.n){
        copy_n(p.pts.get(),n,pts.get());
    }
    ArrayOfPoints& operator=(ArrayOfPoints p){
        swap(n,p.n); pts.swap(p.pts);return *this;
    }
    Point& element(size_t i){
        if (i>=n) throw out_of_range("point");
        return pts[i];
    }
};
class Grid {
    size_t rows;
    int** data;
    void clear(){
        for (size_t i=0;i<rows;++i) delete[] data[i];
        delete[] data;
    }
public:
    Grid(size_t r,size_t c):rows(r),data(new int*[r]{}){
        try { for (size_t i=0;i<r;++i) data[i]=new int[c]{}; }
        catch (...) { clear();throw; }
    }
    Grid(const Grid&)=delete;
    Grid& operator=(const Grid&)=delete;
    ~Grid(){clear();}
    int* operator[](size_t i){return data[i];}
};
int main(){
    int n;
    if (!(cin>>n) || n<1 || n>100000) return 1;
    double* raw=new double[n]{};
    raw[n-1]=2.5; cout<<"last double="<<raw[n-1]<<'\n';
    delete[] raw;
    auto ptr=make_unique<Point[]>(n);
    vector<Point> points(n);
    ptr[0]={1,2}; points.at(0)=ptr[0];
    ArrayOfPoints original(n); original.element(0)=points[0];
    auto duplicate=original; duplicate.element(0).x=9;
    assert(original.element(0).x==1);
    Grid grid(2,3); grid[1][2]=7;
    cout<<"deep copy x: "<<original.element(0).x<<" -> "<<duplicate.element(0).x
        <<", grid[1][2]="<<grid[1][2]<<'\n';
    int id[5][5]{};
    for (int i=0;i<5;++i) id[i][i]=1;
    vector<vector<int>> v={{1,2,3},{4,5}};
    cout<<"row sums: "<<rowSum(id,0)<<' '<<rowSum(v,1)<<'\n';
    Point p[10]={{4,2},{-2,2},{3,4},{0,1},{6,-2},{1,1},{1,0},{2,2},{0,0},{-4,-1}};
    cout<<"first quadrant: "<<count_if(begin(p),end(p),[](auto t){return t.x>0 && t.y>0;})<<'\n';
    Point* order[]={p,p+1,p+2,p+3,p+4};
    std::sort(begin(order),end(order),[](auto a,auto b){return a->x<b->x;});
    for (auto t:order) cout<<'('<<t->x<<','<<t->y<<") ";
    int a[]={5,-1,2};
    cout<<"\nmax="<<maxOf(a,3)<<", strlen(hello)="<<myStrlen("hello")<<'\n';
    for (auto cmp:{asc,desc}) {
        ::sort(a,3,cmp);
        for (auto x:a) cout<<x<<' ';
        cout<<'\n';
    }
    vector<double> grades(100);
    iota(grades.begin(),grades.end(),1.);
    cout<<"highest="<<*max_element(grades.begin(),grades.end())<<'\n';
    vector<int> nums={1,2,3};
    for (int& x:nums) x*=2;
    assert(nums[2]==6);
    vector<string> names={"Wu","Li","Ye","Gu","Ma"};
    std::sort(names.begin(),names.end());
    for (const auto& name:names) cout<<name<<' ';
    cout<<'\n';
}
