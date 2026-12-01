#include <stdio.h>

void anynya(int *a, int *b) {
    int temp;

    if (*a < *b) {
        temp = *a;
        *a = *b;
        *b = temp;
    }
}

int main(void) {
    int a = 5, b = 10;

    printf("До: a = %d, b = %d\n", a, b);

    anynya(&a, &b);

    printf("После: a = %d, b = %d\n", a, b);

    return 0;
}
