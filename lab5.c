#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>
#define MAX 10

// Виведення матриці
void printMatrix(int A[MAX][MAX], int m, int n) {
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            printf("%6d", A[i][j]);
        }
        printf("\n");
    }
}

// Сортування методом Шелла
void shellSort(int A[MAX][MAX], int m, int n,
               long long *comparisons, long long *moves) {

    *comparisons = 0;
    *moves = 0;

    for (int i = 0; i < m; i++) {

        for (int gap = n / 2; gap > 0; gap /= 2) {

            for (int j = gap; j < n; j++) {

                int temp = A[i][j];
                int k = j;

                while (k >= gap) {
                    (*comparisons)++;

                    if (A[i][k - gap] > temp) {
                        A[i][k] = A[i][k - gap];
                        (*moves)++;
                        k -= gap;
                    }
                    else {
                        break;
                    }
                }

                if (k != j) {
                    A[i][k] = temp;
                    (*moves)++;
                }
            }
        }
    }
}

// Виконання одного тестування
void runTest(int A[MAX][MAX], int m, int n, int testType) {
    long long comparisons, moves;

    // Створення початкової матриці
    if (testType == 1) {
        printf("\n========== ТЕСТ 1: ВЖЕ ВІДСОРТОВАНА МАТРИЦЯ ==========\n");

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                A[i][j] = i * 100 + j;
            }
        }
    }
    else if (testType == 2) {
        printf("\n========== ТЕСТ 2: ВИПАДКОВА МАТРИЦЯ ==========\n");

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                A[i][j] = rand() % 101 - 50;
            }
        }
    }
    else {
        printf("\n========== ТЕСТ 3: ОБЕРНЕНО ВІДСОРТОВАНА МАТРИЦЯ ==========\n");

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                A[i][j] = i * 100 + (n - 1 - j);
            }
        }
    }

    // Виведення початкової матриці
    printf("\nПочаткова матриця:\n");
    printMatrix(A, m, n);

    // Виконання сортування
    shellSort(A, m, n, &comparisons, &moves);

    // Виведення відсортованої матриці
    printf("\nМатриця після сортування методом Шелла:\n");
    printMatrix(A, m, n);

    // Виведення кількості операцій
    printf("\nКількість порівнянь елементів: %lld\n", comparisons);
    printf("Кількість переміщень елементів: %lld\n", moves);
}

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    int m, n;
    int A[MAX][MAX];

    srand((unsigned int)time(NULL));

    // Введення розмірів матриці
    printf("Введіть кількість рядків m (від 7 до 10): ");
    if (scanf("%d", &m) != 1) {
        printf("Помилка введення кількості рядків.\n");
        return 1;
    }

    printf("Введіть кількість стовпців n (від 7 до 10): ");
    if (scanf("%d", &n) != 1) {
        printf("Помилка введення кількості стовпців.\n");
        return 1;
    }

    // Перевірка розмірів
    if (m < 7 || m > 10 || n < 7 || n > 10) {
        printf("Помилка: розміри матриці мають бути від 7 до 10.\n");
        return 1;
    }

    // Виконання трьох тестувань
    runTest(A, m, n, 1);
    runTest(A, m, n, 2);
    runTest(A, m, n, 3);

    return 0;
}