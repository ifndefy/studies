#include <stdio.h>
#include <stdlib.h>

void e1() {
    int x = 1, y = 2, z[10];
    int *ip;
    ip = &x;
    printf("ip: %d\n", *ip);
    ip = &y;
    printf("ip: %d\n", *ip);
    ip = &x;
    printf("y: %d\n", y);
    y = *ip;
    printf("y: %d\n", y);

    double *dp;
    y = *ip + 1;
    *ip += 1;
    printf("y: %d\n", y);
}

void swap1(int x, int y) {
    int tmp;
    tmp = x;
    x = y;
    y = tmp;
}

void swap2(int *x, int *y) {
    int tmp;
    tmp = *x;
    *x = *y;
    *y = tmp;
}
void e2() {
    int x = 1, y = 2;
    swap1(x, y);
    printf("x: %d -- y: %d\n", x, y);
    swap2(&x, &y);
    printf("x: %d -- y: %d\n", x, y);
}

int main() {
    e1();
    e2();
    return 0;
}