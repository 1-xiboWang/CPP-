#include "Trapzint.h"
#include <iostream>
#include <iomanip>
#include <exception>
int main(int argc,char**){
    double a=0,b=2,eps=1e-7;
    if(argc>1&&!(std::cin>>a>>b>>eps))return 1;
    MyFunction f;Trapz trapz(f);
    const Integration& method=trapz;
    try{double result=method(a,b,eps);std::cout<<"TRAPZ Int: "<<std::setprecision(7)<<result<<'\n';}
    catch(const std::exception&e){std::cout<<"invalid: "<<e.what()<<'\n';}
}
