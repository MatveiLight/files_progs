#include <stdio.h>

long long rec(int n) {
    long long c;

    if (n == 0) {
        return 1;
    }

    c = rec(n - 1);
    c = c * (4 * n - 2) / (n + 1);

    return c;
}

long long iter(int n) {
    long long c = 1;
    int i;

    for (i = 1; i <= n; i++) {
        c = c * (4 * i - 2) / (i + 1);
    }

    return c;
}

int main(void) {
    int n;
    long long result1, result2;

    printf("Введите n от 0 до 30: ");

    if (scanf("%d", &n) != 1 || n < 0 || n > 30) {
        printf("Ошибка ввода\n");
        return 0;
    }

    result1 = rec(n);
    result2 = iter(n);

    printf("Рекурсивно: %lld\n", result1);
    printf("Итеративно: %lld\n", result2);

    return 0;
}
