#include <stdio.h>
#include <math.h>
#include "add.h"
#include "subtract.h"
#include "multiply.h"
#include "divide.h"

int main(void)
{
    double a, b, result;
    printf("Enter first number: ");
    if (scanf("%lf", &a) != 1 || !isfinite(a)) {
        puts("Invalid number.");
        return 1;
    }
    printf("Enter second number: ");
    if (scanf("%lf", &b) != 1 || !isfinite(b)) {
        puts("Invalid number.");
        return 1;
    }
    printf("\nAddition       : %.2f\n", add(a, b));
    printf("Subtraction    : %.2f\n", subtract(a, b));
    printf("Multiplication : %.2f\n", multiply(a, b));
    if (divide(a, b, &result))
        printf("Division       : %.2f\n", result);
    else
        puts("Division       : error");
    return 0;
}
