#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <math.h>

void usage(const char *prog) {
    printf("Usage:\n");
    printf("  %s base exponent\n", prog);
    printf("  %s -b base -e exponent\n", prog);
    printf("Options:\n");
    printf("  -b    Base number\n");
    printf("  -e    Exponent\n");
    printf("  -h    Show this help\n");
}

int main(int argc, char *argv[]) {
    int opt;
    double base = 0, exponent = 0;
    int b_set = 0, e_set = 0;

    while ((opt = getopt(argc, argv, "hb:e:")) != -1) {
        switch(opt) {
            case 'b': base = atof(optarg); b_set = 1; break;
            case 'e': exponent = atof(optarg); e_set = 1; break;
            case 'h': usage(argv[0]); return 0;
            default: usage(argv[0]); return 1;
        }
    }

    // If not provided via -b/-e, try positional arguments
    if (!b_set || !e_set) {
        if (optind + 1 < argc) {
            base = atof(argv[optind]);
            exponent = atof(argv[optind + 1]);
        } else {
            fprintf(stderr, "Error: base and exponent required\n");
            usage(argv[0]);
            return 1;
        }
    }

    double result = pow(base, exponent);
    printf("%.2f\n", result);

    return 0;
}
