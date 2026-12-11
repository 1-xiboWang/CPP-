#include "account.h"
#include <iostream>
#include <string>
using namespace std;
int main(){
    Date date(2008,11,1);
    SavingsAccount sa1(date,"S3755217",0.015),sa2(date,"02342342",0.015);
    CreditAccount ca(date,"C5392394",10000,0.0005,50);
    Account* accounts[]={&sa1,&sa2,&ca};const int n=sizeof(accounts)/sizeof(Account*);
    cout<<"(d)deposit (w)withdraw (s)show (c)change day (n)next month (e)exit\n";
    char cmd;
    while(true){
        date.show();cout<<"\tTotal: "<<Account::getTotal()<<"\tcommand> ";
        if(!(cin>>cmd))break;
        cout<<'\n';
        if(cmd=='e')break;
        if(cmd=='d'||cmd=='w'){
            int index;double amount;string desc;
            if(!(cin>>index>>amount))return 1;
            getline(cin,desc);
            if(index<0||index>=n){cout<<"Invalid account index\n";continue;}
            if(cmd=='d')accounts[index]->deposit(date,amount,desc);
            else accounts[index]->withdraw(date,amount,desc);
        }else if(cmd=='s'){
            for(int i=0;i<n;++i){cout<<'['<<i<<"] ";accounts[i]->show();cout<<'\n';}
        }else if(cmd=='c'){
            int day;if(!(cin>>day))return 1;
            if(day<date.getDay())cout<<"You cannot specify a previous day\n";
            else if(day>date.getMaxDay())cout<<"Invalid day\n";
            else date=Date(date.getYear(),date.getMonth(),day);
        }else if(cmd=='n'){
            date=date.getMonth()==12?Date(date.getYear()+1,1,1):Date(date.getYear(),date.getMonth()+1,1);
            for(int i=0;i<n;++i)accounts[i]->settle(date);
        }else cout<<"Unknown command\n";
    }
}
