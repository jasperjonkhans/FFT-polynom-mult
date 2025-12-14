#include "handle_input.h"

void print(DTYPE * elems, int n, FILE * output)
{
    if (!output) output = stdout;
    for(int i = 0; i < n; i++)
    {
        double re = (double)creal(elems[i]);
        double im = (double)cimag(elems[i]);
        if (fabs(re) < 1e-4) re = 0.0;
        if (fabs(im) < 1e-4) im = 0.0;
        if (im == 0.0)   fprintf(output, "%.2f  ", re);
        else if (im < 0) fprintf(output, "%.2f - %.2fi  ", re, -im);
        else             fprintf(output, "%.2f + %.2fi  ", re, im);
    }
    fprintf(output, "\n");
}

DTYPE * strto_coeff(char * line, int only_real, int * n)
{   
    (void)only_real;
    int len = 0;
    int in_token = 0;
    for(int k=0; line[k]; k++) {
        if(line[k] != ' ' && line[k] != '\n') {
            if(!in_token) { len++; in_token = 1; }
        } else {
            in_token = 0;
        }
    }
    *n = len;
    DTYPE * coeff = calloc(len, sizeof(DTYPE));
    
    int idx = 0;
    char * token = strtok(line, " \n");
    while(token && idx < len) {
        double re = 0;
        double im = 0;
        
        char * endptr;
        double val1 = strtod(token, &endptr);
        
        if (endptr == token) {
            if (strcmp(token, "i") == 0) im = 1;
            else if (strcmp(token, "-i") == 0) im = -1;
            else if (strcmp(token, "+i") == 0) im = 1;
        } else if (*endptr == '\0') {
            re = val1;
        } else if (*endptr == 'i') {
            im = val1;
        } else if (*endptr == '+' || *endptr == '-') {
            re = val1;
            double val2 = strtod(endptr, &endptr);
            if (*endptr == 'i') im = val2;
        }
        
        coeff[idx] = re + im * I;
        idx++;
        token = strtok(NULL, " \n");
    }
    return coeff;
}

int write_output(args_t args, DTYPE * result, int len)
{
    if (args.output_file) 
    {
        print(result, len, args.output_file); 
        return 0;
    }
    return 1;
}

args_t rand_coeff(int n, int R)
{
    args_t polynoms;
    polynoms.len_a = n;
    polynoms.len_b = n;
    polynoms.coeff_a = malloc(n * sizeof(DTYPE));
    polynoms.coeff_b = malloc(n * sizeof(DTYPE));
    polynoms.output_file = NULL;
    for(int i = 0; i < n; i++)
    {
        polynoms.coeff_a[i] = drand48() + (!R ? drand48() * I : 0);
        polynoms.coeff_b[i] = drand48() + (!R ? drand48() * I : 0);
    }
    return polynoms;
}

args_t get_input(int argc, char ** argv)
{
    FILE * input_file = stdin,  * ouput_file = stdout;
    int random = 0, rand_len = 0, only_real = 0, c;

    while((c = getopt(argc, argv, "i:o:r:R")) != -1)
    {
        switch(c)
        {
            case 'i':
                input_file = fopen(optarg, "r");
                if (!input_file) error("cannot open input file");
                break;
            case 'o':
                ouput_file = fopen(optarg, "w");
                if (!ouput_file) error("cannot open output file");
                break;
            case 'r':
                random = 1;
                rand_len = strtol(optarg, NULL, 10);
                break;
            case 'R':
                only_real = 1;
                break;
            case '?':
            default:
                error("invalid input");
        }
    }

    if(optind != argc)
    {
        error("invalid input | parsing error");
    }

    args_t input;
    input.output_file = ouput_file;
    input.len_a = 0;
    input.len_b = 0;

    if(random)
    {
        input = rand_coeff(rand_len, only_real);
        input.output_file = ouput_file;

        if(input.output_file)
        {
            fprintf(input.output_file, "polynom a:\n");
            print(input.coeff_a, input.len_a, input.output_file);
            fprintf(input.output_file, "polynom b:\n");
            print(input.coeff_b, input.len_b, input.output_file);
            fprintf(input.output_file, "a * b:\n");
        }

        return input;
    }
    
    for(int i = 'a'; i <= 'b'; i++)
    {
        if(input_file == stdin) printf("polynom %c:\n", i);
        char *line = NULL;
        size_t sz = 0;
        ssize_t r = getline(&line, &sz, input_file);
        if (r < 0) { free(line); error("parsing error"); }
        
        int len = 0;
        DTYPE * c = strto_coeff(line, only_real, &len);
        if (i == 'a') { input.coeff_a = c; input.len_a = len; }
        else { input.coeff_b = c; input.len_b = len; }
        
        free(line);
    }

    if(input_file != stdin) fclose(input_file);
    return input;
}