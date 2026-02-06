#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

void usage(const char *prog) {
    printf("Usage:\n");
    printf("  %s number_of_terms\n", prog);
    printf("  %s -n number_of_terms\n", prog);
    printf("Options:\n");
    printf("  -n    Number of terms\n");
    printf("  -h    Show this help\n");
}

int main(int argc, char *argv[]) {
    int opt;
    int n = -1;

    while ((opt = getopt(argc, argv, "hn:")) != -1) {
        switch(opt) {
            case 'n': n = atoi(optarg); break;
            case 'h': usage(argv[0]); return 0;
            default: usage(argv[0]); return 1;
        }
    }

    if (n == -1) {
        if (optind < argc) n = atoi(argv[optind]);
        else {
            fprintf(stderr, "Error: number of terms required\n");
            usage(argv[0]);
            return 1;
        }
    }

    if (n <= 0) {
        fprintf(stderr, "Error: number of terms must be positive\n");
        return 1;
    }

    long long a = 0, b = 1;
    for (int i = 0; i < n; i++) {
        printf("%lld", a);
        if (i != n - 1) printf(" ");
        long long next = a + b;
        a = b;
        b = next;
    }
    printf("\n");

    return 0;
}
