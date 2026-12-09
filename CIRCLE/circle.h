/*
** EPITECH PROJECT, 2026
** circle.h
** File description:
** description
*/

#ifndef CIRCLE_H
    #define CIRCLE_H

    //Includes
    #include <stdio.h>
    #include <stdlib.h>
    #include <stddef.h>
    #include <assert.h>
    #include <math.h>
    #include <time.h>

//structures
typedef struct {
    float x;
    float y;
    float label;
} Point;

typedef struct {
    int rows;
    int cols;
    float *data;
} Matrix;

typedef struct {
    int hidden_size;

    // poids et biais
    Matrix w1;
    Matrix w2;
    Matrix b1;
    Matrix b2;

    //activations
    Matrix a0;
    Matrix a1;
    Matrix a2;
} NeuralNet;

#define MAT_AT(m, r, c) ((m).data[(r) * (m).cols + (c)])

//training.c
void fill_train(Point *);

//matrix.c
Matrix mat_create(int, int);
void mat_free(Matrix *);
void mat_fill(Matrix *, float);
void mat_fill_rand(Matrix, float, float);
void mat_print(Matrix, const char *);
void mat_add(Matrix, Matrix);
void mat_mul(Matrix, Matrix, Matrix);
void mat_apply(Matrix, float(*fn)(float));

//Neural_network.c
float sigmoid(float);
NeuralNet nn_create(int);
void nn_free(NeuralNet *);
float nn_forward(NeuralNet *, float, float);
float nn_train(NeuralNet *, float, float, float, float);

#endif /* CIRCLE_H */
