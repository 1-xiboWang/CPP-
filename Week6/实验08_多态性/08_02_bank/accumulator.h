#ifndef LAB08_ACCUMULATOR_H
#define LAB08_ACCUMULATOR_H
#include "date.h"
class Accumulator {
    Date lastDate;double value,sum;
public:Accumulator(const Date& date,double value):lastDate(date),value(value),sum(0){}
    double getSum(const Date& date)const{return sum+value*(date-lastDate);}
    void change(const Date& date,double v){sum=getSum(date);lastDate=date;value=v;}
    void reset(const Date& date,double v){lastDate=date;value=v;sum=0;}
};
#endif
