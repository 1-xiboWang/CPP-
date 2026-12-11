#ifndef LAB08_TRAPZINT_H
#define LAB08_TRAPZINT_H
class Function {
public:virtual double operator()(double x)const=0;virtual ~Function()=default;
};
class MyFunction:public Function {
public:double operator()(double x)const override;
};
class Integration {
public:virtual double operator()(double a,double b,double eps)const=0;
    virtual ~Integration()=default;
};
class Trapz:public Integration {
    const Function& f;
public:explicit Trapz(const Function& f):f(f){}
    double operator()(double a,double b,double eps)const override;
};
#endif
