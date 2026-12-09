/*
** EPITECH PROJECT, 2026
** parser.c
** File description:
** description
*/

#include "header.h"

static void print_help(void)
{
    printf("this is the help text\n");
}

static int handle_opt(int opt, options_t *opts)
{
    if (opt == 'h') {
        print_help();
        opts->help = true;
        return SUCCESS;
    }
    return put_error("invalid options : '-h' for help\n");
}

int parse_opts(int ac, char **av, options_t *opts)
{
    int opt = 0;

    opterr = 0;
    if (ac < 2) {
        print_help();
        return FAILURE;
    }
    while ((opt = getopt(ac, av, "+h")) != -1) {
        if (handle_opt(opt, opts) == FAILURE)
            return FAILURE;
        if (opts->help == true)
            return SUCCESS;
    }
    return SUCCESS;
}
