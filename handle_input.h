#ifndef HANDLE_INPUT
#define HANDLE_INPUT

#include "poly_math.h"

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

typedef struct args{
    DTYPE * coeff_a;
    int len_a;
    DTYPE * coeff_b;
    int len_b;
    FILE * output_file;
} args_t;

args_t get_input(int argc, char ** argv);
DTYPE * strto_coeff(char * line, int only_real, int * n);
args_t rand_coeff(int n, int R);
int write_output(args_t args, DTYPE * result, int len);

#endif