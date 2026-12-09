#ifndef NN_H
#define NN_H

#include "matrix.h"

typedef struct {
    int hidden_size;

    /* Poids et biais */
    Matrix w1; /* 2 x hidden_size */
    Matrix b1; /* 1 x hidden_size */
    Matrix w2; /* hidden_size x 1 */
    Matrix b2; /* 1 x 1 */

    /* Activations (résultats intermédiaires de chaque couche) */
    Matrix a0; /* 1 x 2 */
    Matrix a1; /* 1 x hidden_size */
    Matrix a2; /* 1 x 1 */
} NeuralNet;

/* Création et libération */
NeuralNet nn_create(int hidden_size);
void      nn_free(NeuralNet *nn);

/* Fonction d'activation */
float     sigmoid(float x);

/* Palier A : prédiction (propagation avant) */
float     nn_forward(NeuralNet *nn, float x0, float x1);

/* Palier B : entraînement sur 1 exemple (x0, x1) -> target */
float     nn_train(NeuralNet *nn, float x0, float x1, float target, float lr);

#endif
