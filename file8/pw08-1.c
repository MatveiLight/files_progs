File1

#ifndef MYARRFUNC_H
#define MYARRFUNC_H

#include <stddef.h>

#define MAX_SIZE 100

int fill(int *arrptr, size_t n);
void print(int *arrptr, size_t n);

int func4(int *arrptr, size_t n, int k, size_t *indices);
int func13(int *arrptr, size_t n, size_t *indices);
long long func22(int *arrptr, size_t n, int k);

#endif

File2


#include <stdio.h>
#include "myarrfunc.h"

/* Заполнение массива */
int fill(int *arrptr, size_t n) {
    size_t i;

    for (i = 0; i < n; i++) {
        printf("arr[%zu] = ", i);

        if (scanf("%d", arrptr + i) != 1) {
            return -1;
        }
    }

    return 0;
}

/* Вывод значений и адресов */
void print(int *arrptr, size_t n) {
    size_t i;

    for (i = 0; i < n; i++) {
        printf("arr[%zu] = %d, адрес: %p\n",
               i, *(arrptr + i), (void *)(arrptr + i));
    }
}

/* Функция 4 */
int func4(int *arrptr, size_t n, int k, size_t *indices) {
    size_t i;
    int count = 0;

    for (i = 0; i < n; i++) {
        if (*(arrptr + i) > k) {
            *(indices + count) = i;
            count++;
        }
    }

    if (count == 0) {
        return -1;
    }

    return count;
}

/* Функция 13 */
int func13(int *arrptr, size_t n, size_t *indices) {
    size_t i;
    size_t min = 0, max = 0;
    size_t temp;
    int count = 0;

    for (i = 1; i < n; i++) {
        if (*(arrptr + i) < *(arrptr + min)) {
            min = i;
        }

        if (*(arrptr + i) > *(arrptr + max)) {
            max = i;
        }
    }

    if (min > max) {
        temp = min;
        min = max;
        max = temp;
    }

    for (i = min + 1; i < max; i++) {
        *(indices + count) = i;
        count++;
    }

    if (count == 0) {
        return -1;
    }

    return count;
}

/* Функция 22 */
long long func22(int *arrptr, size_t n, int k) {
    size_t i;
    long long sum = 0;

    for (i = 0; i < n; i++) {
        if (*(arrptr + i) > k) {
            sum += *(arrptr + i);
        }
    }

    return sum;
}


FIle3


#include <stdio.h>
#include "myarrfunc.h"

int main(void) {
    int arr[MAX_SIZE];
    size_t indices[MAX_SIZE];
    size_t n = 0;
    int size, k, i, count;
    int ready = 0;
    long long sum;
    char choice;

    while (1) {
        printf("\na - Задать размер массива\n"
               "b - Заполнить массив\n"
               "c - Вывести массив и адреса\n"
               "d - Индексы элементов выше k\n"
               "e - Индексы между минимумом и максимумом\n"
               "f - Сумма элементов выше k\n"
               "g - Выход\n"
               "Выберите пункт: ");

        if (scanf(" %c", &choice) != 1) {
            break;
        }

        if (choice == 'g') {
            break;
        }

        switch (choice) {
            case 'a':
                printf("Введите размер массива: ");

                if (scanf("%d", &size) != 1) {
                    printf("Ошибка ввода\n");
                    return 0;
                }

                if (size > 0 && size <= MAX_SIZE) {
                    n = size;
                    ready = 0;
                } else {
                    printf("Размер должен быть от 1 до 100\n");
                }
                break;

            case 'b':
                if (n == 0) {
                    printf("Сначала задайте размер\n");
                } else {
                    if (fill(arr, n) == -1) {
                        printf("Ошибка ввода\n");
                        return 0;
                    }

                    ready = 1;
                }
                break;

            case 'c':
                if (ready == 0) {
                    printf("Сначала заполните массив\n");
                } else {
                    print(arr, n);
                }
                break;

            case 'd':
                if (ready == 0) {
                    printf("Сначала заполните массив\n");
                    break;
                }

                printf("Введите k: ");

                if (scanf("%d", &k) != 1) {
                    printf("Ошибка ввода\n");
                    return 0;
                }

                count = func4(arr, n, k, indices);

                if (count == -1) {
                    printf("Элементы не найдены\n");
                } else {
                    printf("Индексы: ");

                    for (i = 0; i < count; i++) {
                        printf("%zu ", *(indices + i));
                    }

                    printf("\n");
                }
                break;

            case 'e':
                if (ready == 0) {
                    printf("Сначала заполните массив\n");
                    break;
                }

                count = func13(arr, n, indices);

                if (count == -1) {
                    printf("Элементы не найдены\n");
                } else {
                    printf("Индексы: ");

                    for (i = 0; i < count; i++) {
                        printf("%zu ", *(indices + i));
                    }

                    printf("\n");
                }
                break;

            case 'f':
                if (ready == 0) {
                    printf("Сначала заполните массив\n");
                    break;
                }

                printf("Введите k: ");

                if (scanf("%d", &k) != 1) {
                    printf("Ошибка ввода\n");
                    return 0;
                }

                sum = func22(arr, n, k);

                printf("Сумма: %lld\n", sum);
                break;

            default:
                printf("Неверный пункт меню\n");
                break;
        }
    }

    return 0;
}
