#include <stdio.h>

int x = 0;

int bump() {
    extern int x;
    return x++;
}

int main() {
//   int bump();
  printf("bump() returns %d\n", bump());
  printf("bump() returns %d\n", bump());
  printf("bump() returns %d\n", bump());
  printf("bump() returns %d\n", bump());
  printf("bump() returns %d\n", bump());
}