#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

void usage(const char *prog) {
    printf("Usage:\n");
    printf("  %s number\n", prog);
    printf("  %s -r start end\n", prog);
    printf("Options:\n");
    printf("  -r    Check all numbers in range\n");
    printf("  -h    Show this help\n");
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
            if (i % 2 == 0) printf("%d ", i);
        }
        printf("\n");
    } else {
        if (optind >= argc) {
            fprintf(stderr, "Error: number required\n");
            usage(argv[0]);
            return 1;
        }

        int num = atoi(argv[optind]);
        if (num % 2 == 0) printf("Yes, even\n");
        else printf("No, odd\n");
    }

    return 0;
}
