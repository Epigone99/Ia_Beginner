/*
** EPITECH PROJECT, 2026
** header.h
** File description:
** description
*/

#ifndef HEADER_H
    #define HEADER_H
    
    //macros
    #define FAILURE 84
    #define SUCCESS 0
    
    //includes
    #include <stdio.h>
    #include <stdbool.h>
    #include <unistd.h>
    #include <getopt.h>

//structure
typedef struct {
    bool help;
} options_t;

//main
int main(int, char **);

//parser
int parse_opts(int, char **, options_t *);

//error
int put_error(const char *);

#endif /* HEADER_H */
