#ifndef POLY_MATH_H
#define POLY_MATH_H

#include <tgmath.h>
#include <stdlib.h>
#include <stdio.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#define INVERSE  1
#define NORMAL 0

#define DTYPE complex double 

void error(char * msg);
DTYPE * filter_mod(DTYPE * elems, int len, int n);
void print(DTYPE * elems, int n, FILE * stream);
DTYPE * multiply(DTYPE * a, DTYPE * b, int n);
DTYPE * FFT(DTYPE * elems, int n, int inverse);
DTYPE * naive_mult(DTYPE * value_a, DTYPE * value_b, int n);
DTYPE * naive_eval(DTYPE * coeff_a, int n);
DTYPE * zero_padding(DTYPE * elements, int len, int pad_to);
DTYPE * naive_polynomial_multiplication(DTYPE * a, DTYPE * b, int n);

#endif