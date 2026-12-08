#include <stdio.h>

char lower(char c) {
    c >= 'A' && c <= 'Z' ? c = c + 'a' - 'A' : c;
    return c;
}

int main() {
//   int lower();
  printf("Lower M is %c\n", lower('M'));
  printf("Lower x is %c\n", lower('x'));
  printf("Lower @ is %c\n", lower('@'));
  printf("Lower C is %c\n", lower('C'));
}