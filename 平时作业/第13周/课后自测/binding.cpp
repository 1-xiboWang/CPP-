#include <iostream>
#include <memory>
#include <typeinfo>
#include <cassert>
using namespace std;

class Card {
protected:
    int id;
public:
    explicit Card(int n):id(n){}
    virtual ~Card()=default;
    virtual bool canAccess(int room) const=0;
};
struct StudentCard:Card {
    using Card::Card;
    bool canAccess(int room) const override { return room==101; }
};
struct StaffCard:Card {
    using Card::Card;
    bool canAccess(int room) const override { return room==101 || room==201; }
};

namespace diamond {
struct Base0 { int var0=0; };
struct Base1:virtual Base0 {};
struct Base2:virtual Base0 { void fun(){cout<<"Base2::fun()\n";} };
struct Derived:Base1,Base2 {};
void test(){
    Derived d;
    d.var0=42;
    cout<<"single virtual base: "<<d.Base1::var0<<' '<<d.Base2::var0<<'\n';
    assert(&d.Base1::var0==&d.Base2::var0);
    d.Base2::fun();
    Derived* p=&d; p->Base2::fun();
}
}
namespace early {
struct Base1 { void display()const{cout<<"Base1::display()\n";} };
struct Base2:Base1 { void display()const{cout<<"Base2::display()\n";} };
struct Derived:Base2 { void display()const{cout<<"Derived::display()\n";} };
void fun(const Base1* p){p->display();}
void test(){
    Base1 b; Base2 b2; Derived d;
    cout<<"7-3\n"; fun(&b);fun(&d);
    cout<<"8-4 nonvirtual\n";fun(&b);fun(&b2);fun(&d);
}
}
namespace late {
struct Base1 {
#ifdef ABSTRACT
    virtual void display()const=0;
#else
    virtual void display()const{cout<<"Base1::display()\n";}
#endif
    virtual ~Base1()=default;
};
struct Base2:Base1 { void display()const override{cout<<"Base2::display()\n";} };
struct Derived:Base2 { void display()const override{cout<<"Derived::display()\n";} };
void fun(const Base1* p){p->display();}
void test(){
    Base2 second; Derived last;
#if !defined(ABSTRACT) || defined(BAD_OBJECT)
    Base1 first;fun(&first);
#endif
    fun(&second);fun(&last);
}
}
struct Base {
    virtual ~Base(){cout<<"Base destructor\n";}
};
struct Derived:Base {
    ~Derived()override{cout<<"Derived destructor\n";}
};
void inspect(Base* b){
    cout<<"typeid(b)="<<typeid(b).name()<<", typeid(*b)="<<typeid(*b).name()
        <<", Derived? "<<boolalpha<<(dynamic_cast<Derived*>(b)!=nullptr)<<'\n';
}
int main(){
#ifdef ABSTRACT
    cout<<"8-6 abstract base\n";late::test();
#else
    StudentCard s(1); StaffCard t(2);
#ifdef BAD_ACCESS
    cout<<s.id;
#endif
    cout<<"room 201: "<<s.canAccess(201)<<' '<<t.canAccess(201)<<'\n';
    early::test(); diamond::test();
    cout<<"8-4 virtual\n"; late::test();
    cout<<"8-5\n";
    {unique_ptr<Base> p=make_unique<Derived>();}
    cout<<"8-9, 8-10\n";
    Base b; Derived d;
    inspect(&b);inspect(&d);
#endif
}
