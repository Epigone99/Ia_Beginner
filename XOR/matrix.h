#ifndef MATRIX_H
    #define MATRIX_H

    #include <stdlib.h>

typedef struct {
    int rows;
    int cols;
    float *data;
} Matrix;

/* Accès rapide à l'élément (r, c) d'une matrice */
#define MAT_AT(m, r, c) ((m).data[(r) * (m).cols + (c)])

/* Création et libération */
Matrix mat_create(int rows, int cols);
void   mat_free(Matrix *m);

/* Initialisation et affichage */
void   mat_fill(Matrix m, float value);
void   mat_fill_rand(Matrix m, float min, float max);
void   mat_print(Matrix m, const char *name);

/* Opérations de base (sans allocation interne pour éviter les fuites mémoire) */
void   mat_add(Matrix dst, Matrix a);              /* dst += a */
void   mat_mul(Matrix dst, Matrix a, Matrix b);    /* dst = a * b */
void   mat_apply(Matrix m, float (*fn)(float));    /* m[i] = fn(m[i]) */

#endif
