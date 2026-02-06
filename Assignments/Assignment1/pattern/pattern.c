#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

void usage(const char *prog) {
    printf("Usage:\n");
    printf("  %s -s SYMBOL -n ROWS [-p TYPE]\n", prog);
    printf("Options:\n");
    printf("  -s SYMBOL   Symbol to use (required)\n");
    printf("  -n ROWS     Number of rows (required)\n");
    printf("  -p TYPE     Pattern type: triangle, pyramid, diamond (default: triangle)\n");
    printf("  -h          Show this help\n");
}

void triangle(char sym, int n) {
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= i; j++) printf("%c", sym);
        printf("\n");
    }
}

void pyramid(char sym, int n) {
    for (int i = 1; i <= n; i++) {
        for (int s = 0; s < n - i; s++) printf(" ");
        for (int j = 0; j < 2*i - 1; j++) printf("%c", sym);
        printf("\n");
    }
}

void diamond(char sym, int n) {
    // upper pyramid
    for (int i = 1; i <= n; i++) {
        for (int s = 0; s < n - i; s++) printf(" ");
        for (int j = 0; j < 2*i - 1; j++) printf("%c", sym);
        printf("\n");
    }
    // lower inverted pyramid
    for (int i = n-1; i >= 1; i--) {
        for (int s = 0; s < n - i; s++) printf(" ");
        for (int j = 0; j < 2*i - 1; j++) printf("%c", sym);
        printf("\n");
    }
}

int main(int argc, char *argv[]) {
    int opt;
    char sym = '\0';
    int n = 0;
    char pattern_type[20] = "triangle";

    while ((opt = getopt(argc, argv, "s:n:p:h")) != -1) {
        switch(opt) {
            case 's': sym = optarg[0]; break;
            case 'n': n = atoi(optarg); break;
            case 'p': strncpy(pattern_type, optarg, 19); pattern_type[19]='\0'; break;
            case 'h': usage(argv[0]); return 0;
            default: usage(argv[0]); return 1;
        }
    }

    if (sym == '\0' || n <= 0) {
        fprintf(stderr, "Error: symbol (-s) and number of rows (-n) are required\n");
        usage(argv[0]);
        return 1;
    }

    if (strcmp(pattern_type, "triangle") == 0) triangle(sym, n);
    else if (strcmp(pattern_type, "pyramid") == 0) pyramid(sym, n);
    else if (strcmp(pattern_type, "diamond") == 0) diamond(sym, n);
    else {
        fprintf(stderr, "Error: unknown pattern type '%s'\n", pattern_type);
        return 1;
    }

    return 0;
}
