#include <cassert>
#include <iomanip>
#include <iostream>
#include <map>
#include <stdexcept>
#include <string>
#include <utility>

class Clock {
    int hour, minute, second;
public:
    Clock(int h = 0, int m = 0, int s = 0) { setTime(h, m, s); }
    void setTime(int h, int m, int s) {
        if (h < 0 || h > 23 || m < 0 || m > 59 || s < 0 || s > 59)
            throw std::invalid_argument("invalid time");
        hour = h;
        minute = m;
        second = s;
    }
    void showTime() const {
        char old = std::cout.fill('0');
        std::cout << std::setw(2) << hour << ':' << std::setw(2) << minute << ':'
                  << std::setw(2) << second << '\n';
        std::cout.fill(old);
    }
};

class LuojiaCalendar {
    int year, month, day;
    std::map<std::pair<int, int>, std::string> labels;
    static bool valid(int y, int m, int d) {
        if (y < 1 || m < 1 || m > 12 || d < 1) return false;
        int days[]{0,31,28,31,30,31,30,31,31,30,31,30,31};
        if (y % 400 == 0 || (y % 4 == 0 && y % 100 != 0)) days[2]++;
        return d <= days[m];
    }
public:
    LuojiaCalendar(int y, int m, int d) { setDate(y,m,d); }
    void setDate(int y, int m, int d) {
        if (!valid(y,m,d)) throw std::invalid_argument("invalid date");
        year = y;
        month = m;
        day = d;
    }
    void mark(int m, int d, const std::string &label) {
        // 每年固定月日的标注允许闰日。
        if (!valid(2000,m,d)) throw std::invalid_argument("invalid label date");
        labels[{m,d}] = label;
    }
    std::string holiday() const {
        auto it = labels.find({month,day});
        return it == labels.end() ? "" : it->second;
    }
    void show() const {
        std::cout << year << '-' << month << '-' << day << ' ' << holiday() << '\n';
    }
};


// 延续 04.0 的两个类，用组合表示一次上课安排。
class Schedule {
    LuojiaCalendar date;
    Clock start;
public:
    Schedule(const LuojiaCalendar& d, const Clock& c):date(d),start(c) {}
    void reschedule(int h,int m) { start.setTime(h,m,0); }
    void show() const { std::cout<<date.holiday()<<"  "; start.showTime(); }
};
int main() {
    LuojiaCalendar d(2026,10,25);
    d.mark(10,25,"C++");
    Schedule a(d,Clock(8,0,0));
    Schedule b=a;
    b.reschedule(10,30);
    a.show();
    b.show();
}
