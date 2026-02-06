#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

void usage(const char *prog) {
    printf("Usage:\n");
    printf("  %s NUMBER -n N       # Table of NUMBER with N rows\n", prog);
    printf("  %s -r FROM TO        # Full multiplication table FROM to TO\n", prog);
    printf("Options:\n");
    printf("  -n    Number of rows\n");
    printf("  -r    Range FROM TO\n");
    printf("  -h    Show this help\n");
}

int main(int argc, char *argv[]) {
    int opt, n_rows = 10;
    int range_mode = 0;
    int from = 1, to = 10;

    while ((opt = getopt(argc, argv, "hn:r:")) != -1) {
        switch(opt) {
            case 'n': n_rows = atoi(optarg); break;
            case 'r': range_mode = 1; from = atoi(optarg); break;
            case 'h': usage(argv[0]); return 0;
            default: usage(argv[0]); return 1;
        }
    }

    if (range_mode) {
        if (optind >= argc) {
            fprintf(stderr, "Error: specify TO value for range\n");
            usage(argv[0]);
            return 1;
        }
        to = atoi(argv[optind]);
        for (int i = from; i <= to; i++) {
            for (int j = 1; j <= 10; j++) {
                printf("%dx%d=%d\t", i, j, i*j);
            }
            printf("\n");
        }
    } else {
        if (optind >= argc) {
            fprintf(stderr, "Error: number required\n");
            usage(argv[0]);
            return 1;
        }
        int num = atoi(argv[optind]);
        for (int i = 1; i <= n_rows; i++) {
            printf("%dx%d=%d\n", num, i, num*i);
        }
    }

    return 0;
}
