/*
** EPITECH PROJECT, 2026
** error.c
** File description:
** description
*/

#include "header.h"

int put_error(const char *message)
{
    int len = 0;

    if (!message)
        return FAILURE;
    while (message[len] != '\0')
        len++;
    write(2, message, len);
    return FAILURE;
}
