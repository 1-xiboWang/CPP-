#include <algorithm>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

// 匹配距离相同时再按编号排序。
struct Match {
    int id;
    double distance;
    bool operator<(const Match &other) const {
        if (distance != other.distance) return distance < other.distance;
        return id < other.id;
    }
};

template<class T>void check(int week, T value, bool ok) {
    if (!ok) throw std::runtime_error("week " + std::to_string(week));
    std::cout << "Week " << std::setw(2) << std::setfill('0') << week
              << "  PASS  " << value << '\n';
}

int main() {
    std::vector<Match> candidates{{3,2.5},{8,0.5},{2,2.5}};
    std::sort(candidates.begin(),candidates.end());
    std::string ids;
    for (Match m : candidates) ids += std::to_string(m.id) + " ";
    check(14, ids, ids == "8 2 3 ");
}
