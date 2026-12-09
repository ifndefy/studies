/*
The website has way too many bugs with the web browser compiler as well as outdated syntax
This is the last exercise
*/

#include <stdio.h>

void calcpay(float *p, float *r, float *h) {
    float ot_h = 0;
    float payout = 0;
    if (*h > 40.0) {
        ot_h = *h - 40.0;
        payout += (*r * 1.5) * ot_h;
    }
    payout += *r * *h;
    *p = payout;
}

int main() {
  int empno;
  float rate, hours, pay;
//   void calcpay();

  while(1) {
    if ( scanf("%d %f %f",&empno,&rate,&hours) < 3 ) break;
    calcpay(&pay, &rate, &hours);
    printf("Employee=%d Rate=%.2f Hours=%.2f Pay=%.2f\n",empno, rate, hours, pay);
  } 
  return 0;
}

