#include <stdio.h>

int htoi(char s[]) {
    int i = 0;
    int n = 0;
    for (i = 0; s[i] != '\0'; i++) {
        int val;
        if (s[i] >= '0' && s[i] <= '9') {
            val = s[i] - '0';
        }
        else if (s[i] >= 'a' && s[i] <= 'f') {
            val = s[i] - 'a' + 10;
        }
        else if (s[i] >= 'A' && s[i] <= 'F') {
            val = s[i] - 'A' + 10;
        }
        else {
            break;
        }
        n = 16 * n + val;
    }
    return n;
}

int main() {
  int htoi();
  printf("htoi('d805b') = %d\n", htoi("d805b"));
  printf("htoi('f') = %d\n", htoi("f"));
  printf("htoi('F0') = %d\n", htoi("F0"));
  printf("htoi('12fab') = %d\n", htoi("12fab"));
}