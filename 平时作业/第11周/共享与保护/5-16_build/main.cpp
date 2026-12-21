// 用 -DCASE=1、2、3 分别测试参数不足、缺少定义和只声明未调用。
#ifndef CASE
#define CASE 0
#endif

int f(int, int);

int main() {
#if CASE == 1
    return f(1);
#elif CASE == 3
    return 0;
#else
    return f(1, 2) == 3 ? 0 : 1;
#endif
}

#if CASE == 0
int f(int x, int y) {
    return x + y;
}
#endif
