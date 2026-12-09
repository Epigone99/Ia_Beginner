/*
** EPITECH PROJECT, 2026
** nn.c
** File description:
** description
*/

#include "nn.h"
#include "matrix.h"
#include <math.h>
#include <stddef.h>

float sigmoid(float x)
{
    return 1.0f / (1.0f + expf(-x));
}

//créer le neural net
NeuralNet nn_create(int hidden_size)
{
    NeuralNet nn = {0};

    nn.hidden_size = hidden_size;
    nn.w1 = mat_create(2, hidden_size);
    nn.b1 = mat_create(1, hidden_size);
    nn.w2 = mat_create(hidden_size, 1);
    nn.b2 = mat_create(1, 1);

    nn.a0 = mat_create(1, 2);
    nn.a1 = mat_create(1, hidden_size);
    nn.a2 = mat_create(1, 1);

    /* Initialisation Xavier (adapte l'amplitude au nombre de neurones) */
    float limit1 = sqrtf(6.0f / (float)(2 + hidden_size));
    float limit2 = sqrtf(6.0f / (float)(hidden_size + 1));

    mat_fill_rand(nn.w1, -limit1, limit1);
    mat_fill(nn.b1, 0.0f);
    mat_fill_rand(nn.w2, -limit2, limit2);
    mat_fill(nn.b2, 0.0f);
    return nn;
}

//free le neural net
void nn_free(NeuralNet *nn)
{
    if (nn == NULL)
        return;
    mat_free(&nn->w1);
    mat_free(&nn->b1);
    mat_free(&nn->w2);
    mat_free(&nn->b2);
    mat_free(&nn->a0);
    mat_free(&nn->a1);
    mat_free(&nn->a2);
}

//calculs pour chaque bloc
float nn_forward(NeuralNet *nn, float x0, float x1)
{
    MAT_AT(nn->a0, 0, 0) = x0;
    MAT_AT(nn->a0, 0, 1) = x1;
    
    // 2. couche cachée a1
    mat_mul(nn->a1, nn->a0, nn->w1);
    mat_add(nn->a1, nn->b1);
    mat_apply(nn->a1, sigmoid);

    //couche de sortie a2
    mat_mul(nn->a2, nn->a1, nn->w2);
    mat_add(nn->a2, nn->b2);
    mat_apply(nn->a2, sigmoid);

    return MAT_AT(nn->a2, 0, 0);
}

float nn_train(NeuralNet *nn, float x0, float x1, float target, float lr)
{
    //faire une prédiction
    float pred = nn_forward(nn, x0, x1);

    //on mesure de combien on s'est trompé
    float err = pred - target;
    float loss = err * err;

    //signal de correction pour la couche de sortie
    float d2 = err * pred * (1.0f - pred);

    for (int j = 0; j < nn->hidden_size; j++) {
        float h = MAT_AT(nn->a1, 0, j);

        //responsabilité du neurone j calculé avant de modifier w2 !!
        float d1 = d2 * MAT_AT(nn->w2, j, 0) * h * (1.0f - h);

        //mise à jour du poids vers la sortie
        MAT_AT(nn->w2, j, 0) -= lr * h * d2;

        //mise à jour du biais et des poids d'entrée du neurone j
        MAT_AT(nn->b1, 0, j) -= lr * d1;
        MAT_AT(nn->w1, 0, j) -= lr * x0 * d1;
        MAT_AT(nn->w1, 1, j) -= lr * x1 * d1;
    }

    //MAJ du biais de sortie
    MAT_AT(nn->b2, 0, 0) -= lr * d2;

    return loss;
}




