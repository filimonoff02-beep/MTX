#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#define DONE 0 // OK;
#define FAIL 1 // Ошибка, некорректная матрица;
#define ERROR                                                                  \
  2 // Ошибка вычисления (несовпадающие размеры матриц; матрица, для которой
    // нельзя провести вычисления и т. д.).

#define SUCCESS 1 // для сравнения матриц
#define FAILURE 0

typedef struct matrix_struct {
  double **matrix;
  int rows;
  int columns;
} matrix_t;

int f_get_minor(matrix_t *A, int row, int col, matrix_t *minor);
int f_create_matrix(int rows, int columns, matrix_t *result);
void f_remove_matrix(matrix_t *A);
int f_eq_matrix(matrix_t *A, matrix_t *B);
int f_sum_matrix(matrix_t *A, matrix_t *B, matrix_t *result);
int f_sub_matrix(matrix_t *A, matrix_t *B, matrix_t *result);
int f_mult_number(matrix_t *A, double number, matrix_t *result);
int f_mult_matrix(matrix_t *A, matrix_t *B, matrix_t *result);
int f_transpose(matrix_t *A, matrix_t *result);
int f_calc_complements(matrix_t *A, matrix_t *result);
int f_determinant(matrix_t *A, double *result);
int f_inverse_matrix(matrix_t *A, matrix_t *result);
