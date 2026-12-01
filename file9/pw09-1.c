File1 

#ifndef MATRIXFUNC_H
#define MATRIXFUNC_H

#include <stddef.h>

#define MAX_SIZE 10

int fill(int *matptr, size_t rows, size_t cols);

void print(int *matptr, size_t rows, size_t cols);

int func4(int *matptr, size_t rows, size_t cols,
          size_t *row, size_t *col);

long long func15(int *matptr, size_t rows,
                 size_t cols, int k);

int func23(int *matptr, size_t rows, size_t cols,
           size_t *row, size_t *col);

#endif


File2


#include <stdio.h>
#include "matrixfunc.h"

/* Заполнение матрицы */
int fill(int *matptr, size_t rows, size_t cols) {
    size_t i, j;

    for (i = 0; i < rows; i++) {
        for (j = 0; j < cols; j++) {
            printf("mat[%zu][%zu] = ", i, j);

            if (scanf("%d", matptr + i * cols + j) != 1) {
                return -1;
            }
        }
    }

    return 0;
}

/* Вывод матрицы и адресов */
void print(int *matptr, size_t rows, size_t cols) {
    size_t i, j;

    printf("Матрица:\n");

    for (i = 0; i < rows; i++) {
        for (j = 0; j < cols; j++) {
            printf("%5d", *(matptr + i * cols + j));
        }

        printf("\n");
    }

    printf("\nАдреса элементов:\n");

    for (i = 0; i < rows; i++) {
        for (j = 0; j < cols; j++) {
            printf("mat[%zu][%zu] = %d, адрес: %p\n",
                   i, j, *(matptr + i * cols + j),
                   (void *)(matptr + i * cols + j));
        }
    }
}

/* Функция 4 */
int func4(int *matptr, size_t rows, size_t cols,
          size_t *row, size_t *col) {
    size_t i, j;
    int min;

    if (rows == 0 || cols == 0) {
        return -1;
    }

    min = *matptr;
    *row = 0;
    *col = 0;

    for (i = 0; i < rows; i++) {
        for (j = 0; j < cols; j++) {
            if (*(matptr + i * cols + j) < min) {
                min = *(matptr + i * cols + j);
                *row = i;
                *col = j;
            }
        }
    }

    return 0;
}

/* Функция 15 */
long long func15(int *matptr, size_t rows,
                 size_t cols, int k) {
    size_t i, j;
    long long sum = 0;

    for (i = 0; i < rows; i++) {
        for (j = 0; j < cols; j++) {
            if (*(matptr + i * cols + j) > k) {
                sum += *(matptr + i * cols + j);
            }
        }
    }

    return sum;
}

/* Функция 23 */
int func23(int *matptr, size_t rows, size_t cols,
           size_t *row, size_t *col) {
    size_t i, j;
    int found = 0;

    for (i = 0; i < rows; i++) {
        for (j = 0; j < cols; j++) {
            if (*(matptr + i * cols + j) > 0) {
                *row = i;
                *col = j;
                found = 1;
            }
        }
    }

    if (found == 0) {
        return -1;
    }

    return 0;
}


File3


#include <stdio.h>
#include "matrixfunc.h"

int main(void) {
    int mat[MAX_SIZE * MAX_SIZE];

    size_t rows = 0, cols = 0;
    size_t row, col;

    int r, c, k;
    int ready = 0;
    long long sum;
    char choice;

    while (1) {
        printf("\na - Задать размер матрицы\n"
               "b - Заполнить матрицу\n"
               "c - Вывести матрицу и адреса\n"
               "d - Индексы минимального элемента\n"
               "e - Сумма элементов выше k\n"
               "f - Индексы последнего положительного\n"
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
                printf("Введите количество строк и столбцов: ");

                if (scanf("%d %d", &r, &c) != 2) {
                    printf("Ошибка ввода\n");
                    return 0;
                }

                if (r > 0 && r <= MAX_SIZE &&
                    c > 0 && c <= MAX_SIZE) {
                    rows = r;
                    cols = c;
                    ready = 0;
                } else {
                    printf("Размеры должны быть от 1 до 10\n");
                }
                break;

            case 'b':
                if (rows == 0 || cols == 0) {
                    printf("Сначала задайте размер\n");
                } else {
                    if (fill(mat, rows, cols) == -1) {
                        printf("Ошибка ввода\n");
                        return 0;
                    }

                    ready = 1;
                }
                break;

            case 'c':
                if (ready == 0) {
                    printf("Сначала заполните матрицу\n");
                } else {
                    print(mat, rows, cols);
                }
                break;

            case 'd':
                if (ready == 0) {
                    printf("Сначала заполните матрицу\n");
                    break;
                }

                if (func4(mat, rows, cols, &row, &col) == 0) {
                    printf("Строка: %zu, столбец: %zu\n",
                           row, col);
                } else {
                    printf("Элемент не найден\n");
                }
                break;

            case 'e':
                if (ready == 0) {
                    printf("Сначала заполните матрицу\n");
                    break;
                }

                printf("Введите k: ");

                if (scanf("%d", &k) != 1) {
                    printf("Ошибка ввода\n");
                    return 0;
                }

                sum = func15(mat, rows, cols, k);

                printf("Сумма: %lld\n", sum);
                break;

            case 'f':
                if (ready == 0) {
                    printf("Сначала заполните матрицу\n");
                    break;
                }

                if (func23(mat, rows, cols, &row, &col) == 0) {
                    printf("Строка: %zu, столбец: %zu\n",
                           row, col);
                } else {
                    printf("Положительные элементы не найдены\n");
                }
                break;

            default:
                printf("Неверный пункт меню\n");
                break;
        }
    }

    return 0;
}
