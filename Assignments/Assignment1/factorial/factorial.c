#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

void usage(const char *prog) {
    printf("Usage:\n");
    printf("  %s number\n", prog);
    printf("Options:\n");
    printf("  -r    Use recursive algorithm\n");
    printf("  -i    Use iterative algorithm (default)\n");
    printf("  -h    Show this help\n");
}

long factorial_iter(int n) {
    long result = 1;
    for (int i = 2; i <= n; i++) result *= i;
    return result;
}

long factorial_rec(int n) {
    if (n <= 1) return 1;
    return n * factorial_rec(n - 1);
}

int main(int argc, char *argv[]) {
    int opt;
    int recursive = 0; // default iterative

    while ((opt = getopt(argc, argv, "rih")) != -1) {
        switch(opt) {
            case 'r': recursive = 1; break;
            case 'i': recursive = 0; break;
            case 'h': usage(argv[0]); return 0;
            default: usage(argv[0]); return 1;
        }
    }

    if (optind >= argc) {
        fprintf(stderr, "Error: number required\n");
        usage(argv[0]);
        return 1;
    }

    int n = atoi(argv[optind]);
    if (n < 0) {
        fprintf(stderr, "Error: factorial undefined for negative numbers\n");
        return 1;
    }

    long result = recursive ? factorial_rec(n) : factorial_iter(n);
    printf("%ld\n", result);

    return 0;
}
