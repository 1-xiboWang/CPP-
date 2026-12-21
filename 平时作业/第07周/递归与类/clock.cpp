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

int main() {
    Clock myClock;
    myClock.showTime();
    myClock.setTime(8,5,9);
    myClock.showTime();
    try {
        myClock.setTime(24,0,0);
        return 1;
    } catch (const std::invalid_argument &e) {
        std::cout << e.what() << ", unchanged: ";
        myClock.showTime();
    }
    LuojiaCalendar calendar(2024,2,29);
    calendar.mark(1,1,"New Year's Day");
    calendar.mark(10,1,"National Day");
    assert(calendar.holiday().empty());
    calendar.show();
    calendar.setDate(2026,10,1);
    assert(calendar.holiday() == "National Day");
    calendar.show();
    try {
        calendar.setDate(2025,2,29);
        return 1;
    } catch (const std::invalid_argument &e) {
        std::cout << e.what() << ", unchanged: ";
        calendar.show();
    }
}
