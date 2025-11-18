#include "f_matrix.h"
#include <math.h>
#include <stdlib.h>

int f_create_matrix(int rows, int columns, matrix_t *result) {
  if (rows <= 0 || columns <= 0 || result == NULL)
    return FAIL;
  result->rows = rows;
  result->columns = columns;
  result->matrix = (double **)calloc(rows, sizeof(double *));
  if (!result->matrix) {
    result->rows = 0;
    result->columns = 0;
    return FAIL;
  }
  for (int i = 0; i < rows; i++) {
    result->matrix[i] = (double *)calloc(columns, sizeof(double));
    if (!result->matrix[i]) {
      for (int j = 0; j < i; j++)
        free(result->matrix[j]);
      free(result->matrix);
      result->matrix = NULL;
      result->rows = 0;
      result->columns = 0;
      return FAIL;
    }
  }
  return DONE;
}

void f_remove_matrix(matrix_t *A) {
  if (!A || !A->matrix)
    return;
  for (int i = 0; i < A->rows; i++)
    free(A->matrix[i]);
  free(A->matrix);
  A->matrix = NULL;
  A->rows = 0;
  A->columns = 0;
}

int f_eq_matrix(matrix_t *A, matrix_t *B) {
  if (!A || !B || !A->matrix || !B->matrix)
    return FAILURE;
  if (A->rows != B->rows || A->columns != B->columns)
    return FAILURE;
  for (int i = 0; i < A->rows; i++) {
    for (int j = 0; j < A->columns; j++) {
      if (fabs(A->matrix[i][j] - B->matrix[i][j]) > 1e-6)
        return FAILURE;
    }
  }
  return SUCCESS;
}

int f_sum_matrix(matrix_t *A, matrix_t *B, matrix_t *result) {
  if (!A || !B || !result)
    return FAIL;
  if (!A->matrix || !B->matrix)
    return FAIL;
  if (A->rows != B->rows || A->columns != B->columns)
    return ERROR;
  if (f_create_matrix(A->rows, A->columns, result) != DONE)
    return FAIL;

  for (int i = 0; i < A->rows; i++)
    for (int j = 0; j < A->columns; j++)
      result->matrix[i][j] = A->matrix[i][j] + B->matrix[i][j];
  return DONE;
}

int f_sub_matrix(matrix_t *A, matrix_t *B, matrix_t *result) {
  if (!A || !B || !result)
    return FAIL;
  if (!A->matrix || !B->matrix)
    return FAIL;
  if (A->rows != B->rows || A->columns != B->columns)
    return ERROR;
  if (f_create_matrix(A->rows, A->columns, result) != DONE)
    return FAIL;

  for (int i = 0; i < A->rows; i++)
    for (int j = 0; j < A->columns; j++)
      result->matrix[i][j] = A->matrix[i][j] - B->matrix[i][j];
  return DONE;
}

int f_mult_number(matrix_t *A, double number, matrix_t *result) {
  if (!A || !A->matrix)
    return FAIL;
  if (f_create_matrix(A->rows, A->columns, result) != DONE)
    return FAIL;

  for (int i = 0; i < A->rows; i++)
    for (int j = 0; j < A->columns; j++)
      result->matrix[i][j] = A->matrix[i][j] * number;
  return DONE;
}

int f_mult_matrix(matrix_t *A, matrix_t *B, matrix_t *result) {
  if (!A || !B || !A->matrix || !B->matrix)
    return FAIL;
  if (A->columns != B->rows)
    return ERROR;
  if (f_create_matrix(A->rows, B->columns, result) != DONE)
    return FAIL;

  for (int i = 0; i < A->rows; i++) {
    for (int j = 0; j < B->columns; j++) {
      double sum = 0.0;
      for (int k = 0; k < A->columns; k++) {
        sum += A->matrix[i][k] * B->matrix[k][j];
      }
      result->matrix[i][j] = sum;
    }
  }
  return DONE;
}

int f_transpose(matrix_t *A, matrix_t *result) {
  if (!A || !A->matrix)
    return FAIL;
  if (f_create_matrix(A->columns, A->rows, result) != DONE)
    return FAIL;

  for (int i = 0; i < A->rows; i++)
    for (int j = 0; j < A->columns; j++)
      result->matrix[j][i] = A->matrix[i][j];
  return DONE;
}

int f_get_minor(matrix_t *A, int row, int col, matrix_t *minor) {
  if (!A || !minor || A->rows <= 1 || A->columns <= 1)
    return ERROR;
  if (row < 0 || row >= A->rows || col < 0 || col >= A->columns)
    return ERROR;
  if (f_create_matrix(A->rows - 1, A->columns - 1, minor) != DONE)
    return ERROR;

  int minor_i = 0;
  for (int i = 0; i < A->rows; i++) {
    if (i == row)
      continue;
    int minor_j = 0;
    for (int j = 0; j < A->columns; j++) {
      if (j == col)
        continue;
      minor->matrix[minor_i][minor_j] = A->matrix[i][j];
      minor_j++;
    }
    minor_i++;
  }
  return DONE;
}

int f_calc_complements(matrix_t *A, matrix_t *result) {
  if (!A || !result || A->rows != A->columns || A->rows <= 0)
    return ERROR;
  if (f_create_matrix(A->rows, A->columns, result) != DONE)
    return ERROR;

  matrix_t minor;
  double det;
  for (int i = 0; i < A->rows; i++) {
    for (int j = 0; j < A->columns; j++) {
      if (f_get_minor(A, i, j, &minor) != DONE) {
        f_remove_matrix(result);
        return ERROR;
      }
      if (f_determinant(&minor, &det) != DONE) {
        f_remove_matrix(&minor);
        f_remove_matrix(result);
        return ERROR;
      }
      result->matrix[i][j] = ((i + j) % 2 == 0 ? 1 : -1) * det;
      f_remove_matrix(&minor);
    }
  }
  return DONE;
}

int f_determinant(matrix_t *A, double *result) {
  if (!A || !result)
    return FAIL;
  if (A->rows != A->columns)
    return FAIL;

  int n = A->rows;
  if (n == 1) {
    *result = A->matrix[0][0];
    return DONE;
  }
  if (n == 2) {
    *result =
        A->matrix[0][0] * A->matrix[1][1] - A->matrix[0][1] * A->matrix[1][0];
    return DONE;
  }

  double det = 0.0;
  matrix_t minor;
  for (int j = 0; j < n; j++) {
    if (f_get_minor(A, 0, j, &minor) != DONE)
      return FAIL;
    double minor_det = 0.0;
    if (f_determinant(&minor, &minor_det) != DONE) {
      f_remove_matrix(&minor);
      return FAIL;
    }
    int sign = (j % 2 == 0) ? 1 : -1;
    double term = sign * A->matrix[0][j] * minor_det;
    det += term;
    f_remove_matrix(&minor);
  }
  *result = det;
  return DONE;
}

int f_inverse_matrix(matrix_t *A, matrix_t *result) {
  if (!A || !result)
    return FAIL;
  if (A->rows != A->columns)
    return FAIL;

  double det = 0.0;
  if (f_determinant(A, &det) != DONE)
    return FAIL;
  if (fabs(det) < 1e-12)
    return FAIL; // Обработка нулевого определителя с допуском

  matrix_t complements;
  if (f_calc_complements(A, &complements) != DONE)
    return FAIL;

  matrix_t transposed;
  if (f_transpose(&complements, &transposed) != DONE) {
    f_remove_matrix(&complements);
    return FAIL;
  }
  f_remove_matrix(&complements);

  if (f_create_matrix(A->rows, A->columns, result) != DONE) {
    f_remove_matrix(&transposed);
    return FAIL;
  }

  for (int i = 0; i < transposed.rows; i++)
    for (int j = 0; j < transposed.columns; j++)
      result->matrix[i][j] = transposed.matrix[i][j] / det;

  f_remove_matrix(&transposed);
  return DONE;
}
