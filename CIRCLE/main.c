/*
** EPITECH PROJECT, 2026
** main.c
** File description:
** description
*/

#include "circle.h"

int main(void)
{
    srand((unsigned int)time(NULL));
    NeuralNet nn = nn_create(16);
    Point trainer[200];
    Point final_test[100];

    for (int i = 0; i < 200; i++) {
        fill_train(&trainer[i]);
        if (i < 100)
            fill_train(&final_test[i]);
    }
    for (int epoch = 0; epoch < 2000; epoch++) {
        float loss = 0.0f;
        for (int t = 0; t < 200; t++) {
            loss += nn_train(&nn, trainer[t].x, trainer[t].y, trainer[t].label, 0.1f);
        }
        if (epoch % 400 == 0)
            printf("epoch %5d | loss = %f\n", epoch, loss / 200.0f);
    }

    int ok = 0;
    for (int c = 0; c < 100; c++) {
        float pred = nn_forward(&nn, final_test[c].x, final_test[c].y);
        if ((pred > 0.5f) == (final_test[c].label > 0.5f))
            ok++;
    }
    printf("\nAccuracy : %d / 100 (%.1f%%)\n\n", ok, (float)ok);

    for (float y = 1.0f; y >= -1.05f; y -= 0.1f) {
        for (float x = -1.0f; x <= 1.05f; x += 0.1f) {
            printf("%s", (nn_forward(&nn, x, y) > 0.6f) ? "# " : ". ");
        }
        printf("\n");
    }

    nn_free(&nn);
    return 0;
}
