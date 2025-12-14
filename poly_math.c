#include "poly_math.h"

void error(char * msg){
    printf(msg);
    exit(EXIT_FAILURE);
}

DTYPE * filter_mod(DTYPE * elems, int len, int n)
{   
    DTYPE * new = malloc(((len + 1) / n) * sizeof(DTYPE));
    for(int i = 0; i < len; i++)
    {
        if(i % n == 0)
        {
            new[i / n] = elems[i];
        }
    }
    return new;
}

DTYPE * multiply(DTYPE * a, DTYPE * b, int n)
{
    DTYPE * c = malloc(n * sizeof(DTYPE));
    for(int i = 0; i < n; i++)
    {
        c[i] = a[i] * b[i];
    }
    return c;
}

DTYPE * FFT(DTYPE * elems, int n, int inverse)
{
    if(n == 1)
    {
        DTYPE * copy = malloc(sizeof(DTYPE));
        *copy = *elems;
        return copy;
    }
    
    DTYPE w = inverse ? exp(-2 * M_PI * I / n) : exp(2 * M_PI * I / n);

    DTYPE * P_e = filter_mod(elems, n, 2);
    DTYPE * P_o = filter_mod(elems + 1, n, 2);

    DTYPE * y_e = FFT(P_e, n/2, inverse);
    DTYPE * y_o = FFT(P_o, n/2, inverse);
    
    free(P_e);
    free(P_o);

    DTYPE * y = malloc(n * sizeof(DTYPE));
    for(int j = 0; j < n/2; j++)
    {
        DTYPE w_j = pow(w, j);
        y[j]       = y_e[j] + w_j * y_o[j];
        y[j + n/2] = y_e[j] - w_j * y_o[j];

        if(inverse)
        {
            y[j] /= 2;
            y[j + n/2] /= 2;
        }
    }
    free(y_e);free(y_o);
    return y;
}

DTYPE * naive_mult(DTYPE * value_a, DTYPE * value_b, int n)
{
    DTYPE * value_c = calloc(n, sizeof(DTYPE));
    for(int i = 0; i < n; i++)
    {
        for(int j = 0; j < n; j++) {
            value_c[i] += value_a[j] * value_b[(i - j + n) % n];
        }
    }
    return value_c;
}

DTYPE * naive_eval(DTYPE * coeff_a, int n){
    // n is degree of polynomial a
    DTYPE * value_a = calloc(2*(n + 1), sizeof(DTYPE));
    for(int i = 0; i < 2*(n + 1); i++)
    {
        for(int j = 0; j < n; j++)
        {
            value_a[i] += coeff_a[j] * cpow(i, j);
        }
    }
    return value_a;
}

DTYPE * zero_padding(DTYPE * elements, int len, int pad_to){
    DTYPE * padded = calloc(pad_to, sizeof(DTYPE));
    for(int i = 0; i < len; i++)
    {
        padded[i] = elements[i];
    }
    return padded;
}

DTYPE * naive_polynomial_multiplication(DTYPE * a, DTYPE * b, int n)
{
    DTYPE * c = calloc(2 * n, sizeof(DTYPE)); // calloc initialisiert mit 0
    
    for(int i = 0; i < n; i++)
    {
        for(int j = 0; j < n; j++) 
        {
            // c[k] = sum(a[i] * b[j]) wobei i+j = k
            c[i + j] += a[i] * b[j];
        }
    }
    return c;
}