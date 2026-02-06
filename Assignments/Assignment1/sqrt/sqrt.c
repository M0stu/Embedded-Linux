#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <math.h>

void usage(const char *prog) {
    printf("Usage:\n");
    printf("  %s number\n", prog);
    printf("Options:\n");
    printf("  -p N    Set decimal precision (default 0)\n");
    printf("  -h      Show this help\n");
}

int main(int argc, char *argv[]) {
    int opt;
    int precision = 0;

    while ((opt = getopt(argc, argv, "hp:")) != -1) {
        switch(opt) {
            case 'p': precision = atoi(optarg); break;
            case 'h': usage(argv[0]); return 0;
            default: usage(argv[0]); return 1;
        }
    }

    if (optind >= argc) {
        fprintf(stderr, "Error: number required\n");
        usage(argv[0]);
        return 1;
    }

    double num = atof(argv[optind]);
    if (num < 0) {
        fprintf(stderr, "Error: cannot compute square root of negative number\n");
        return 1;
    }

    double result = sqrt(num);
    printf("%.*f\n", precision, result);

    return 0;
}
