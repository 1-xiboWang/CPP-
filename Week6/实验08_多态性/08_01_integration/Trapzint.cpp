#include "Trapzint.h"
#include <cmath>
#include <stdexcept>
double MyFunction::operator()(double x)const {
    if(x<=-1)throw std::invalid_argument("log domain");
    return std::log(1.0+x)/(1.0+x*x);
}
double Trapz::operator()(double a,double b,double eps)const {
    if(!(eps>0)||!std::isfinite(eps))throw std::invalid_argument("eps must be positive");
    if(a==b)return 0;
    int n=1;double h=b-a;double tn=h*(f(a)+f(b))/2;
    for(int iteration=0;iteration<25;++iteration){
        double sum=0;
        for(int k=0;k<n;++k)sum+=f(a+(k+0.5)*h);
        double t2n=(tn+h*sum)/2.0;
        if(std::fabs(t2n-tn)<eps)return t2n;
        tn=t2n;n*=2;h/=2;
    }
    throw std::runtime_error("iteration limit");
}
