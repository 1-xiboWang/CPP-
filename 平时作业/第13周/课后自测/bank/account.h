#ifndef LAB08_ACCOUNT_H
#define LAB08_ACCOUNT_H
#include "date.h"
#include "accumulator.h"
#include <string>
class Account {
    std::string id;double balance;static double total;
protected:Account(const Date& date,const std::string& id);
    void record(const Date& date,double amount,const std::string& desc);
    void error(const std::string& msg)const;
public:virtual ~Account()=default;
    const std::string& getId()const{return id;}
    double getBalance()const{return balance;}
    static double getTotal(){return total;}
    virtual void deposit(const Date&,double,const std::string&)=0;
    virtual void withdraw(const Date&,double,const std::string&)=0;
    virtual void settle(const Date&)=0;
    virtual void show()const;
};
class SavingsAccount:public Account {
    Accumulator acc;double rate;
public:SavingsAccount(const Date&,const std::string&,double);
    double getRate()const{return rate;}
    void deposit(const Date&,double,const std::string&)override;
    void withdraw(const Date&,double,const std::string&)override;
    void settle(const Date&)override;
};
class CreditAccount:public Account {
    Accumulator acc;double credit,rate,fee;
    double getDebt()const{return getBalance()<0?getBalance():0;}
public:CreditAccount(const Date&,const std::string&,double,double,double);
    double getCredit()const{return credit;}double getRate()const{return rate;}
    double getFee()const{return fee;}
    double getAvailableCredit()const{return credit+getDebt();}
    void deposit(const Date&,double,const std::string&)override;
    void withdraw(const Date&,double,const std::string&)override;
    void settle(const Date&)override;
    void show()const override;
};
#endif
