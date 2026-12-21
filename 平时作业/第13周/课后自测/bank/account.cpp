#include "account.h"
#include <iostream>
#include <cmath>
double Account::total=0;
Account::Account(const Date& date,const std::string& id):id(id),balance(0){
    date.show();std::cout<<"\t#"<<id<<" created\n";
}
void Account::record(const Date& date,double amount,const std::string& desc){
    amount=std::round(amount*100)/100;balance+=amount;total+=amount;
    date.show();std::cout<<"\t#"<<id<<'\t'<<amount<<'\t'<<balance<<'\t'<<desc<<'\n';
}
void Account::error(const std::string& msg)const{std::cout<<"Error #"<<id<<": "<<msg<<'\n';}
void Account::show()const{std::cout<<id<<"\tBalance: "<<balance;}
SavingsAccount::SavingsAccount(const Date& d,const std::string& id,double r):Account(d,id),acc(d,0),rate(r){}
void SavingsAccount::deposit(const Date& d,double a,const std::string& s){
    if(!(a>0)){error("amount must be positive");return;}record(d,a,s);acc.change(d,getBalance());
}
void SavingsAccount::withdraw(const Date& d,double a,const std::string& s){
    if(!(a>0)){error("amount must be positive");return;}
    if(a>getBalance()){error("insufficient balance");return;}record(d,-a,s);acc.change(d,getBalance());
}
void SavingsAccount::settle(const Date& d){
    if(d.getMonth()==1){double interest=acc.getSum(d)*rate/(d-Date(d.getYear()-1,1,1));
        if(interest!=0)record(d,interest,"interest");
        acc.reset(d,getBalance());}
}
CreditAccount::CreditAccount(const Date& d,const std::string& id,double c,double r,double f):Account(d,id),acc(d,0),credit(c),rate(r),fee(f){}
void CreditAccount::deposit(const Date& d,double a,const std::string& s){
    if(!(a>0)){error("amount must be positive");return;}record(d,a,s);acc.change(d,getDebt());
}
void CreditAccount::withdraw(const Date& d,double a,const std::string& s){
    if(!(a>0)){error("amount must be positive");return;}
    if(a>getBalance()+credit){error("credit limit exceeded");return;}record(d,-a,s);acc.change(d,getDebt());
}
void CreditAccount::settle(const Date& d){
    double interest=acc.getSum(d)*rate;
    if(interest!=0)record(d,interest,"interest");
    if(d.getMonth()==1)record(d,-fee,"annual fee");
    acc.reset(d,getDebt());
}
void CreditAccount::show()const{Account::show();std::cout<<"\tAvailable credit:"<<getAvailableCredit();}
