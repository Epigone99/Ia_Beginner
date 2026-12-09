/*
** EPITECH PROJECT, 2026
** matrix.c
** File description:
** description
*/

#include "matrix.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

// crée la structure Matrix
Matrix mat_create(int rows, int cols)
{
    Matrix m = {0};

    if (rows <= 0 || cols <= 0)
        return m;
    m.rows = rows;
    m.cols = cols;
    m.data = calloc((size_t)(rows * cols), sizeof(float));
    if (m.data == NULL)
        return (Matrix){0};
    return m;
}

// free la structure Matrix
void mat_free(Matrix *m)
{
    if (m == NULL)
        return;
    free(m->data);
    m->data = NULL;
    m->rows = 0;
    m->cols = 0;
}

// fill avec la value que l'on veut
void mat_fill(Matrix m, float value)
{
    for (int i = 0; i < m.rows * m.cols; i++) {
        m.data[i] = value;
    }
}

// première itération, nombres randoms
void mat_fill_rand(Matrix m, float min, float max)
{
    for (int i = 0; i < m.rows * m.cols; i++) {
        float t = (float)rand() / (float)RAND_MAX;
        m.data[i] = min + t * (max - min);
    }
}

// print Matrix
void mat_print(Matrix m, const char *name)
{
    printf("%s = [\n", name);
    for (int r = 0; r < m.rows; r++) {
        for (int c = 0; c < m.cols; c++) {
            printf(" %6.3f", MAT_AT(m, r, c));
        }
        printf("\n");
    }
    printf("]\n");
}

// additions de Matrix
void mat_add(Matrix dst, Matrix a)
{
    assert(dst.rows == a.rows && dst.cols == a.cols);
    for (int i = 0; i < dst.rows * dst.cols; i++) {
        dst.data[i] += a.data[i];
    }
}

// multiplication de Matrix, core du réseau
void mat_mul(Matrix dst, Matrix a, Matrix b)
{
    assert(a.cols == b.rows);
    assert(dst.rows == a.rows && dst.cols == b.cols);
    for (int r = 0; r < dst.rows; r++) {
        for (int c = 0; c < dst.cols; c++) {
            float sum = 0.0f;
            for (int k = 0; k < a.cols; k++) {
                sum += MAT_AT(a, r, k) * MAT_AT(b, k, c);
            }
            MAT_AT(dst, r, c) = sum;
        }
    }
}

// sert de fonction d'activation pour appliquer la fonction sigmoid
void mat_apply(Matrix m, float (*fn)(float))
{
    for (int i = 0; i < m.rows * m.cols; i++) {
        m.data[i] = fn(m.data[i]);
    }
}
