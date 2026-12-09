/*
** EPITECH PROJECT, 2026
** main.c
** File description:
** description
*/

#include "header.h"

int main(int argc, char **argv)
{
    options_t opts = {0};

    if (parse_opts(argc, argv, &opts) == FAILURE)
        return FAILURE;
    return SUCCESS;
}
