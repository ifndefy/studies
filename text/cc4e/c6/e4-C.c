#include <stdio.h>

static bumpNum = 0;

void start(int startNum) {
    bumpNum = startNum;
}

int bump() {
    return bumpNum++;
}

int main() {
//   int bump();
//   void start();
  printf("bump() returns %d\n", bump());
  printf("bump() returns %d\n", bump());
  printf("bump() returns %d\n", bump());
  start(42);
  printf("bump() returns %d\n", bump());
  printf("bump() returns %d\n", bump());
}