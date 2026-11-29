#include <stdio.h>
#include <stdlib.h>

int main() {
    int N, M;

    printf("Введите количество строк и столбцов: ");
    scanf("%d %d", &N, &M);
    if (N < 2 || M < 4) {
        printf("Ошибка! Матрица должна быть минимум 2x4.\n");
        return 1;
    }

    int* matrix = malloc(N*M* sizeof(int));
    printf("Введите элементы матрицы:\n");
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            printf("matrix[%d][%d] = ", i, j);
            scanf("%d", &matrix[M*i+j]);
        }
    }

    printf("\n Исходная матрица:\n");
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            printf("%4d ", matrix[M*i+j]);
        }
        printf("\n");
   }
//1
    int summa = 0;
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {

            if (i + j > M - 1) {
                if (matrix[M*i+j] < 0) {
                    summa = summa + matrix[M*i+j];
                }
            }
        }
    }
    printf("\n1. Сумма отрицательных под побочной диагональю = %d\n", summa);
//2
    int min_plus = 0;
    int stroka_min = -1;
    int est_plus = 0;

    for (int i = 0; i < N; i++) {
        int chislo = matrix[M*i+1];
        if (chislo > 0) {
            if (est_plus == 0 || chislo < min_plus) {
                min_plus = chislo;
                stroka_min = i;
                est_plus = 1;
            }
        }
    }
//3
    if (est_plus == 1) {
        printf("2. Минимальный положительный во 2-м столбце = %d (строка %d)\n", min_plus, stroka_min + 1);
    } else {
        printf("2. Во 2-м столбце нет положительных чисел.\n");
    }
    if (est_plus == 1) {
        int temp = matrix[M*1+3];
        matrix[M*1+3] = matrix[M*stroka_min+1];
        matrix[M*stroka_min+1] = temp;

        printf("3. Поменяли местами минимальный элемент 2-го столбца с a24.\n");
        printf("\nМатрица после обмена:\n");
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < M; j++) {
                printf("%4d ", matrix[M*i+j]);
            }
            printf("\n");
        }
    } else {
        printf("3. Обмен невозможен: нет положительного элемента во 2-м столбце.\n");
    }
    free(matrix);

    return 0;
}
