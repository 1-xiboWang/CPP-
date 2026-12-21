#include <iostream>
#include <cstdlib>
#include <string>
#include <limits>
#include <stdexcept>
#include <cassert>

namespace demo {
template<class T> T abs(T x) {
    if constexpr (std::numeric_limits<T>::is_integer && std::numeric_limits<T>::is_signed)
        if (x == std::numeric_limits<T>::min()) throw std::overflow_error("abs");
    return x < T{} ? -x : x;
}
}
template<class T> void outputArray(const T *a,int n) {
    for (int i=0;i<n;++i) std::cout << a[i] << (i+1==n?'\n':' ');
}
struct Student { int id; float gpa; };
template<class T> class Store {
    T item{};
    bool haveValue=false;
public:
    bool isEmpty() const { return !haveValue; }
    void putElem(const T &value) { item=value; haveValue=true; }
    T &getElem();
};
template<class T> T &Store<T>::getElem() {
    if (isEmpty()) {
        std::cout << "No item present!\n";
        std::exit(1);  // 按例 9-2 复现空读分支，日常使用先检查 isEmpty()
    }
    return item;
}
template<unsigned N> struct Factorial {
    static constexpr unsigned VALUE = N * Factorial<N-1>::VALUE;
};
template<> struct Factorial<0> { static constexpr unsigned VALUE = 1; };
static_assert(Factorial<6>::VALUE == 720);
static int slots[Factorial<6>::VALUE];
template<class T> T myMax(T a,T b) { return a<b?b:a; }
template<class T> T* myMax(T* a,T* b) {
    if (!a || !b) throw std::invalid_argument("empty pointer");
    return *a<*b?b:a;
}
template<unsigned I=1,class T,class... Tail>
void printLn(const T& head,const Tail&... tail) {
    std::cout << I << ". " << head << '\n';
    if constexpr (sizeof...(Tail)) printLn<I+1>(tail...);
}
int main(int argc,char** argv) {
    using namespace std;
    Store<double> d;
    if (argc==2 && string(argv[1])=="empty") {
        Store<int> s1,s2;
        s1.putElem(3); s2.putElem(-7);
        cout << s1.getElem() << "  " << s2.getElem() << endl;
        Store<Student> s3; s3.putElem({1000,23});
        cout << "The student id is " << s3.getElem().id << endl;
        cout << "Retrieving object D... " << d.getElem() << endl;
        return 1;
    }
    cout << "abs: " << demo::abs(-5) << ' ' << demo::abs(-5.5) << '\n';
    int a[]={1,2,3,4,5}; double b[]={1.1,2.2,3.3,4.4,5.5};
    char c[]="hello"; string words[]={"C++","array","string"};
    outputArray(a,5); outputArray(b,5); outputArray(c,5); outputArray(words,3);
    if (d.isEmpty()) cout << "D is empty; read skipped\n";
    int x=3,y=7;
    assert(myMax(&x,&y)==&y);
    cout << "6! = " << Factorial<6>::VALUE << ", slots = " << sizeof(slots)/sizeof(int)
         << ", *myMax(&x,&y) = " << *myMax(&x,&y) << '\n';
    printLn("array",42,3.14);
}
