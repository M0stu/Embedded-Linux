#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

void usage(const char *prog) {
    printf("Usage:\n");
    printf("  %s NUMBER              # Check single number\n", prog);
    printf("  %s -r FROM TO          # Find perfect numbers in range\n", prog);
    printf("Options:\n");
    printf("  -r    Range mode FROM TO\n");
    printf("  -v    Verbose: show divisors\n");
    printf("  -h    Show help\n");
}

int is_perfect(int num, int verbose) {
    int sum = 0;
    int first = 1;
    for(int i = 1; i <= num/2; i++) {
        if(num % i == 0) {
            sum += i;
            if(verbose) {
                if(!first) printf(" + ");
                printf("%d", i);
                first = 0;
            }
        }
    }
    if(verbose) printf(" = %d\n", sum);
    return sum == num;
}

int main(int argc, char *argv[]) {
    int opt;
    int range_mode = 0, verbose = 0;
    int from=0, to=0;

    while((opt = getopt(argc, argv, "rvh")) != -1) {
        switch(opt) {
            case 'r': range_mode = 1; break;
            case 'v': verbose = 1; break;
            case 'h': usage(argv[0]); return 0;
            default: usage(argv[0]); return 1;
        }
    }

    if(range_mode) {
        if(optind + 1 >= argc) {
            fprintf(stderr, "Error: specify FROM and TO values\n");
            usage(argv[0]);
            return 1;
        }
        from = atoi(argv[optind]);
        to = atoi(argv[optind+1]);
        for(int num = from; num <= to; num++) {
            if(is_perfect(num, verbose))
                printf("%d\n", num);
        }
    } else {
        if(optind >= argc) {
            fprintf(stderr, "Error: number required\n");
            usage(argv[0]);
            return 1;
        }
        int num = atoi(argv[optind]);
        if(is_perfect(num, verbose))
            printf("Yes, perfect\n");
        else
            printf("No, not perfect\n");
    }

    return 0;
}
