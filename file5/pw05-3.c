#include <stdio.h>

int main(void) {
    int n, i;
    double sum, factorial;

    printf("Введите N: ");

    while (scanf("%d", &n) == 1 && n > 0) {
        sum = 0.0;
        factorial = 1.0;

        for (i = 1; i <= n; i++) {
            factorial = factorial * i;
            sum = sum + 1.0 / factorial;
        }

        printf("SUM: %.6f\n", sum);
        printf("Введите N: ");
    }

    return 0;
}
