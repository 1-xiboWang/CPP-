#include "account.h"
#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <list>
#include <memory>
#include <sstream>
#include <vector>
using namespace std;

// 两种容器都只保存观察指针，owners 单独管理实际账户的生存期。
template<class T> class Array {
    vector<T> data;
public:
    size_t getSize() const { return data.size(); }
    void resize(size_t n) { data.resize(n); }
    T& operator[](size_t i) { return data.at(i); }
    void append(T value) {
        resize(getSize()+1);
        (*this)[getSize()-1]=value;
    }
    void removeAt(size_t i) {
        for (size_t j=i+1;j<getSize();++j) data[j-1]=data[j];
        resize(getSize()-1);
    }
    auto begin(){return data.begin();}
    auto end(){return data.end();}
};
template<class T> class LinkedList {
    list<T> data;
public:
    size_t getSize() const { return data.size(); }
    T& operator[](size_t i) { return *next(data.begin(),i); }
    void append(T value) { data.push_back(value); }
    void removeAt(size_t i) { data.erase(next(data.begin(),i)); }
    auto begin(){return data.begin();}
    auto end(){return data.end();}
};
// 基金账户用份额计量，申购和赎回的金额按当前净值折算。净值改变时确认收益。
class FundAccount:public Account {
    double units=0,nav=1;
public:
    FundAccount(const Date& d,const string& id):Account(d,id){}
    void deposit(const Date& d,double a,const string& why) override {
        if (a<=0) { error("invalid amount");return; }
        units+=a/nav; record(d,a,why);
    }
    void withdraw(const Date& d,double a,const string& why) override {
        if (a<=0 || a/nav>units+1e-9) { error("invalid redemption");return; }
        units-=a/nav; record(d,-a,why);
    }
    void revalue(const Date& d,double v) {
        if (v<=0) { error("invalid NAV");return; }
        nav=v; record(d,units*nav-getBalance(),"revalue");
    }
    void show()const override { Account::show();cout<<"  units="<<units<<"  NAV="<<nav; }
    void settle(const Date&) override {}
};
template<class Container> int run() {
    Date date(2008,11,1);
    vector<unique_ptr<Account>> owners;
    Container accounts;
    string line;
    cout << fixed << setprecision(2);
    while (getline(cin,line)) {
        istringstream in(line);
        string op,id,desc;
        if (!(in>>op)) continue;
        cout<<"> "<<line<<'\n';
        if (op=="e") break;
        if (op=="a") {
            char type;
            double rate,credit,fee;
            if (!(in>>type>>id)) return 1;
            if (any_of(accounts.begin(),accounts.end(),[&](Account* a){return a->getId()==id;})) {
                cout<<"duplicate account\n";continue;
            }
            unique_ptr<Account> item;
            if (type=='s' && (in>>rate) && rate>=0)
                item=make_unique<SavingsAccount>(date,id,rate);
            else if (type=='c' && (in>>credit>>rate>>fee) && min({credit,rate,fee})>=0)
                item=make_unique<CreditAccount>(date,id,credit,rate,fee);
            else if (type=='f') item=make_unique<FundAccount>(date,id);
            else return 1;
            owners.push_back(move(item));
            accounts.append(owners.back().get());
        } else if (op=="c") {
            int day;
            if (!(in>>day) || day<date.getDay() || day>date.getMaxDay()) return 1;
            date=Date(date.getYear(),date.getMonth(),day);
        } else if (op=="n") {
            date=date.getMonth()==12?Date(date.getYear()+1,1,1):Date(date.getYear(),date.getMonth()+1,1);
            for (auto a:accounts) a->settle(date);
        } else if (op=="s") {
            int i=0;
            for (auto a:accounts) { cout<<"["<<i++<<"] ";a->show();cout<<'\n'; }
            cout<<"Total: "<<Account::getTotal()<<'\n';
        } else {
            size_t i;
            if (!(in>>i) || i>=accounts.getSize()) { cout<<"invalid index\n";continue; }
            auto a=accounts[i];
            if (op=="close" || op=="x") {
                if (abs(a->getBalance())>=0.005) { cout<<"settle balance first\n";continue; }
                accounts.removeAt(i);
                owners.erase(owners.begin()+i);
                cout<<"closed\n";continue;
            }
            double amount;
            if (!(in>>amount) || !isfinite(amount)) return 1;
            getline(in,desc);
            if (op=="d") a->deposit(date,amount,desc);
            else if (op=="w") a->withdraw(date,amount,desc);
            else if (op=="v") {
                auto f=dynamic_cast<FundAccount*>(a);
                if (f) f->revalue(date,amount); else cout<<"not a fund\n";
            } else return 1;
        }
    }
    return 0;
}
int main(int argc,char** argv) {
    if (argc>1 && string(argv[1])=="list") return run<LinkedList<Account*>>();
    return run<Array<Account*>>();
}
