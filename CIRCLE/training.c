/*
** EPITECH PROJECT, 2026
** training.c
** File description:
** description
*/

#include "circle.h"

float rand_float(float min, float max)
{
    float t = ((float)rand() / (float)RAND_MAX);
    return (min + t * (max - min));
}

void fill_train(Point *T)
{
    T->x = rand_float(-1.0f, 1.0f);
    T->y = rand_float(-1.0f, 1.0f);
    T->label = ((T->x * T->x + T->y * T->y) < 0.7f * 0.7f) ? 1.0f : 0.0f;
}
