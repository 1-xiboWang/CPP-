#include <array>
#include <iostream>
#include <string>
#include <type_traits>
#include <vector>

class OBAtom;
class OBBond;
class OBResidue;
using OBAtomIterator = std::vector<OBAtom*>::iterator;
using OBBondIterator = std::vector<OBBond*>::iterator;
using OBResidueIterator = std::vector<OBResidue*>::iterator;
using Real = double;
using Name = std::string;
template<class T> using Vec = std::vector<T>;
template<class T, class U> auto add(T a, U b) -> decltype(a+b) { return a+b; }

template<class T, size_t M, size_t N>
class Matrix {
    std::array<std::array<T, N>, M> rows{};
public:
    auto& operator[](size_t i) { return rows.at(i); }
    const auto& operator[](size_t i) const { return rows.at(i); }
    Matrix operator+(const Matrix& other) const {
        Matrix result;
        for (size_t i=0; i<M; ++i)
            for (size_t j=0; j<N; ++j)
                result[i][j] = rows[i][j] + other[i][j];
        return result;
    }
};
int main() {
    int x=5;
    const int y=7;
    auto a=x;
    auto b=y;
    auto& c=y;
    auto p=&x;
    auto d=add(x,0.5);
    static_assert(std::is_same_v<decltype(a),int>);
    static_assert(std::is_same_v<decltype(b),int>);
    static_assert(std::is_same_v<decltype(c),const int&>);
    static_assert(std::is_same_v<decltype(p),int*>);
    static_assert(std::is_same_v<decltype(d),double>);
    static_assert(std::is_same_v<decltype(x),int>);
    static_assert(std::is_same_v<decltype((x)),int&>);
    static_assert(std::is_same_v<decltype(y),const int>);
    static_assert(std::is_same_v<decltype(*p),int&>);
    static_assert(std::is_same_v<decltype(x+y),int>);

    auto print=[](const auto& item){ std::cout << item << '\n'; };
    decltype(print) output = print;
    for (auto item : Vec<int>{a,b,c,*p}) output(item);
    output(d);
    Matrix<Real,2,2> m;
    m[0][0] = 1.25;
    output((m+m)[0][0]);
}
