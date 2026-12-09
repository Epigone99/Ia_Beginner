/*
** EPITECH PROJECT, 2026
** main.c
** File description:
** description
*/

#include "nn.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(void)
{
    srand((unsigned int)time(NULL));
    NeuralNet nn = nn_create(16);

    printf("--- Avant entrainement ---\n");
    printf("0 ^ 0 = %f\n", nn_forward(&nn, 0, 0));
    printf("0 ^ 1 = %f\n", nn_forward(&nn, 0, 1));
    printf("1 ^ 0 = %f\n", nn_forward(&nn, 1, 0));
    printf("1 ^ 1 = %f\n", nn_forward(&nn, 1, 1));

    for (int epoch = 0; epoch < 10000; epoch++) {
        float loss = 0.0f;
        loss += nn_train(&nn, 0, 0, 0, 0.5f);
        loss += nn_train(&nn, 0, 1, 1, 0.5f);
        loss += nn_train(&nn, 1, 0, 1, 0.5f);
        loss += nn_train(&nn, 1, 1, 0, 0.5f);
        if (epoch % 2000 == 0)
            printf("epoch %5d | loss = %f\n", epoch, loss / 4.0f);
    }

    printf("\n--- Apres entrainement ---\n");
    printf("0 ^ 0 = %f\n", nn_forward(&nn, 0, 0));
    printf("0 ^ 1 = %f\n", nn_forward(&nn, 0, 1));
    printf("1 ^ 0 = %f\n", nn_forward(&nn, 1, 0));
    printf("1 ^ 1 = %f\n", nn_forward(&nn, 1, 1));

    nn_free(&nn);
    return 0;
}
