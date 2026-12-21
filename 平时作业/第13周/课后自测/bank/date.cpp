#include "date.h"
#include <iostream>
#include <stdexcept>
Date::Date(int y,int m,int d):year(y),month(m),day(d),totalDays(0){
    if(y<1||m<1||m>12||d<1||d>getMaxDay())throw std::invalid_argument("Invalid date");
    int previous=y-1;totalDays=365*previous+previous/4-previous/100+previous/400;
    const int days[]={31,28,31,30,31,30,31,31,30,31,30,31};
    for(int i=1;i<m;++i)totalDays+=days[i-1]+(i==2&&isLeapYear()?1:0);
    totalDays+=d;
}
int Date::getMaxDay()const{
    const int days[]={31,28,31,30,31,30,31,31,30,31,30,31};
    return days[month-1]+(month==2&&isLeapYear()?1:0);
}
void Date::show()const{std::cout<<year<<'-'<<month<<'-'<<day;}
