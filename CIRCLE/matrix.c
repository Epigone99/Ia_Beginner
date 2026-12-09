/*
** EPITECH PROJECT, 2026
** matrix.c
** File description:
** description
*/

#include "circle.h"

Matrix mat_create(int r, int c)
{
    Matrix m = {0};

    if (r <= 0 || c <= 0)
        return m;
    m.rows = r;
    m.cols = c;
    m.data = calloc((size_t)(r * c), sizeof(float));
    if (m.data == NULL)
        return (Matrix){0};
    return m;
}

void mat_free(Matrix *m)
{
    if (m == NULL)
        return;

    free(m->data);
    m->data = NULL;
    m->rows = 0;
    m->cols = 0;
}

/* -------------------------------------------------------------*/

void mat_fill(Matrix *m, float value)
{
    for (int i = 0; i < m->rows * m->cols; i++) {
        m->data[i] = value;
    }
}

void mat_fill_rand(Matrix m, float min, float max)
{
    for (int i = 0; i < m.rows * m.cols; i++) {
        float t = (float)rand() / (float)RAND_MAX;
        m.data[i] = min + t * (max - min);
    }
}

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

/*--------------------------------------------------------------*/

void mat_add(Matrix dst, Matrix a)
{
    assert(dst.rows == a.rows && dst.cols == a.cols);
    for (int i = 0; i < dst.rows * dst.cols; i++) {
        dst.data[i] += a.data[i];
    }
}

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

void mat_apply(Matrix m, float(*fn)(float))
{
    for (int i = 0; i < m.rows * m.cols; i++) {
        m.data[i] = fn(m.data[i]);
    }
}
