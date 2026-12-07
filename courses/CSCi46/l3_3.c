/*
Prompt:
Displays a 2 column ouput where the first column contains the given set of x values and the second column contains the sigmund formulated value of x
Each column of values is stored in a separate array.
Values are stored with 3 decimal values.

Compilation:
    gcc in -o out -lm
*/

#include <stdio.h>
#include <math.h>

float sigmoid(float x)
{
    /*
    Purpose: Computes the sigmoid function
    Formula: sigmoid(x) = 1/(1+e^(-x))
    Accepts: Floats
    Returns: Floats
    */
    return 1 / (1 + exp(-x));
}

int main() {
    float x[11] = {-5.000, -4.000, -3.000, -2.000, -1.000, 0.000, 1.000, 2.000, 3.000, 4.000, 5.000};
    float sig_x[11] = {};
    printf("X\tSigmoid X");
    for (int i = 0; i < 11; i++) {
        sig_x[i] = sigmoid(x[i]);
        printf("%.3f\t%.3f\n", x[i], sig_x[i]);
    }

    return 0;
}