#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

void usage(const char *prog) {
    printf("Usage:\n");
    printf("  %s N          # Normal triangle\n", prog);
    printf("  %s -r N       # Right aligned triangle\n", prog);
    printf("  %s -i N       # Inverted triangle\n", prog);
    printf("Options:\n");
    printf("  -r    Right aligned\n");
    printf("  -i    Inverted triangle\n");
    printf("  -h    Show this help\n");
}

int main(int argc, char *argv[]) {
    int opt;
    int right = 0, inverted = 0;

    while ((opt = getopt(argc, argv, "rih")) != -1) {
        switch(opt) {
            case 'r': right = 1; break;
            case 'i': inverted = 1; break;
            case 'h': usage(argv[0]); return 0;
            default: usage(argv[0]); return 1;
        }
    }

    if (optind >= argc) {
        fprintf(stderr, "Error: N required\n");
        usage(argv[0]);
        return 1;
    }

    int N = atoi(argv[optind]);
    if (N <= 0) {
        fprintf(stderr, "Error: N must be positive\n");
        return 1;
    }

    if (!inverted) {
        for (int i = 1; i <= N; i++) {
            if (right) {
                for (int s = 0; s < N - i; s++) printf(" ");
            }
            for (int j = 1; j <= i; j++) {
                printf("%d", j);
                if (j < i) printf(" ");
            }
            printf("\n");
        }
    } else {
        for (int i = N; i >= 1; i--) {
            if (right) {
                for (int s = 0; s < N - i; s++) printf(" ");
            }
            for (int j = 1; j <= i; j++) {
                printf("%d", j);
                if (j < i) printf(" ");
            }
            printf("\n");
        }
    }

    return 0;
}
