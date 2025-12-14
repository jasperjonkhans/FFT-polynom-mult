#include "poly_math.h"
#include "handle_input.h"

int main(int argc, char ** argv)
{   
    args_t args = get_input(argc, argv);
    
    int len_a = args.len_a;
    int len_b = args.len_b;
    int result_len = len_a + len_b - 1;
    
    int fft_len = 1;
    while(fft_len < result_len) fft_len *= 2;
    
    DTYPE * pcoeff_a = zero_padding(args.coeff_a, len_a, fft_len);
    DTYPE * pcoeff_b = zero_padding(args.coeff_b, len_b, fft_len);
    
    DTYPE * value_a = FFT(pcoeff_a, fft_len, NORMAL);
    DTYPE * value_b = FFT(pcoeff_b, fft_len, NORMAL);
    
    DTYPE * value_c = multiply(value_a, value_b, fft_len);
    
    DTYPE * coeff_c = FFT(value_c, fft_len, INVERSE);
    
    write_output(args, coeff_c, result_len);
    
    free(pcoeff_a); free(pcoeff_b);
    free(value_a); free(value_b); free(value_c);
    free(coeff_c);
    free(args.coeff_a); free(args.coeff_b);
    if(args.output_file && args.output_file != stdout) fclose(args.output_file);
    
    return EXIT_SUCCESS;
}