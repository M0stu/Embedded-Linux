#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <math.h>

void usage(const char *prog) {
    printf("Usage:\n");
    printf("  %s NUMBER              # Check single number\n", prog);
    printf("  %s -r FROM TO          # Find Armstrong numbers in range\n", prog);
    printf("Options:\n");
    printf("  -r    Range mode FROM TO\n");
    printf("  -v    Verbose: show calculation\n");
    printf("  -h    Show help\n");
}

int count_digits(int num) {
    int count = 0;
    int temp = num;
    if(temp == 0) return 1;
    while(temp) { temp /= 10; count++; }
    return count;
}

int is_armstrong(int num, int verbose) {
    int n = count_digits(num);
    int sum = 0, temp = num;

    int digits[10]; // store digits for verbose
    int i = 0;
    while(temp) {
        digits[i++] = temp % 10;
        temp /= 10;
    }

    for(int j = 0; j < n; j++)
        sum += pow(digits[j], n);

    if(verbose) {
        for(int j = n-1; j >=0; j--) {
            printf("%d^%d", digits[j], n);
            if(j>0) printf(" + ");
        }
        printf(" = %d\n", sum);
    }

    return sum == num;
}

int main(int argc, char *argv[]) {
    int opt;
    int range_mode = 0, verbose = 0;
    int from=0, to=0;

    while ((opt = getopt(argc, argv, "r:vh")) != -1) {
        switch(opt) {
            case 'r': range_mode = 1; from = atoi(optarg); break;
            case 'v': verbose = 1; break;
            case 'h': usage(argv[0]); return 0;
            default: usage(argv[0]); return 1;
        }
    }

    if(range_mode) {
        if(optind >= argc) {
            fprintf(stderr, "Error: specify TO value for range\n");
            usage(argv[0]);
            return 1;
        }
        to = atoi(argv[optind]);
        for(int num = from; num <= to; num++) {
            if(is_armstrong(num, verbose)) printf("%d\n", num);
        }
    } else {
        if(optind >= argc) {
            fprintf(stderr, "Error: number required\n");
            usage(argv[0]);
            return 1;
        }
        int num = atoi(argv[optind]);
        if(is_armstrong(num, verbose))
            printf("Yes, Armstrong\n");
        else
            printf("No, not Armstrong\n");
    }

    return 0;
}
