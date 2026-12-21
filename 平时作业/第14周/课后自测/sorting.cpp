#include <iostream>
#include <algorithm>
#include <cassert>
#include <vector>
using namespace std;

template<class T> int seqSearch(const T a[],int n,const T& x) {
    for (int i=0;i<n;++i) if (a[i]==x) return i;
    return -1;
}
template<class T> int binSearch(const T a[],int n,const T& x) {
    int lo=0,hi=n;  // 左闭右开，前提是数组递增
    while (lo<hi) {
        int m=lo+(hi-lo)/2;
        if (a[m]==x) return m;
        if (a[m]<x) lo=m+1;
        else hi=m;
    }
    return -1;
}
template<class T> void show(const char* name,int i,const vector<T>& a) {
    cout << name << " #" << i << "  ";
    for (auto x:a) cout << x << ' ';
    cout << '\n';
}
template<class T> void insertion(vector<T> a) {
    for (int i=1;i<int(a.size());++i) {
        T x=a[i]; int j=i;
        while (j>0 && x<a[j-1]) { a[j]=a[j-1]; --j; }
        a[j]=x;
        show("insert",i,a);
    }
    assert(is_sorted(a.begin(),a.end()));
}
template<class T> void selection(vector<T> a) {
    for (int i=0;i+1<int(a.size());++i) {
        int k=i;
        for (int j=i+1;j<int(a.size());++j) if (a[j]<a[k]) k=j;
        swap(a[i],a[k]); show("select",i+1,a);
    }
    assert(is_sorted(a.begin(),a.end()));
}
template<class T> int bubbleSort(vector<T>& a) {
    int passes=0;
    for (int end=int(a.size())-1;end>0;--end) {
        bool swapped=false;
        for (int i=0;i<end;++i) if (a[i+1]<a[i]) {
            swap(a[i+1],a[i]); swapped=true;
        }
        show("bubble",++passes,a);
        if (!swapped) break;
    }
    assert(is_sorted(a.begin(),a.end()));
    return passes;
}
int main() {
    vector<int> a={8,5,2,4,3},almost={1,2,3,5,4};
    show("start ",0,a);
    insertion(a); selection(a); bubbleSort(a);
    cout << "seq(4)=" << seqSearch(a.data(),5,4)
         << ", bin(4)=" << binSearch(a.data(),5,4) << ", bin(6)=" << binSearch(a.data(),5,6) << '\n';
    show("almost",0,almost);
    int passes=bubbleSort(almost);
    cout << "early stop after " << passes << " passes\n";
    assert(passes==2 && seqSearch(a.data(),5,6)==-1 && binSearch(a.data(),0,4)==-1);
}
