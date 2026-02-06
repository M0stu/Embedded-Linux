#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <math.h>

void usage(const char *prog) {
    printf("Usage:\n");
    printf("  %s number\n", prog);
    printf("  %s -r start end\n", prog);
    printf("Options:\n");
    printf("  -r    Find primes in range\n");
    printf("  -h    Show this help\n");
}

int is_prime(int n) {
    if (n < 2) return 0;
    if (n == 2) return 1;
    if (n % 2 == 0) return 0;
    int limit = (int)sqrt(n);
    for (int i = 3; i <= limit; i += 2)
        if (n % i == 0) return 0;
    return 1;
}

int main(int argc, char *argv[]) {
    int opt;
    int range_flag = 0;

    while ((opt = getopt(argc, argv, "hr")) != -1) {
        switch(opt) {
            case 'r': range_flag = 1; break;
            case 'h': usage(argv[0]); return 0;
            default: usage(argv[0]); return 1;
        }
    }

    if (range_flag) {
        if (optind + 1 >= argc) {
            fprintf(stderr, "Error: start and end required for range\n");
            usage(argv[0]);
            return 1;
        }

        int start = atoi(argv[optind]);
        int end = atoi(argv[optind + 1]);
        for (int i = start; i <= end; i++) {
            if (is_prime(i)) printf("%d ", i);
        }
        printf("\n");
    } else {
        if (optind >= argc) {
            fprintf(stderr, "Error: number required\n");
            usage(argv[0]);
            return 1;
        }

        int num = atoi(argv[optind]);
        if (is_prime(num)) printf("Yes, prime\n");
        else printf("Not prime\n");
    }

    return 0;
}