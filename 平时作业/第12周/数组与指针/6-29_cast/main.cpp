#include <iostream>

int main() {
    int arr[] = {1, 2, 3};
#ifdef ORIGINAL
    // 课件原例。类型不匹配，解引用会导致未定义行为。
    double* p = reinterpret_cast<double*>(&arr[0]);
    *p = 5;
#else
    int* p = &arr[0];
    *p = 5;
#endif
    std::cout << arr[0] << ' ' << arr[1] << ' ' << arr[2] << '\n';
}
