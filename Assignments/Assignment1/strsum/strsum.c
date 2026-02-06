#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <ctype.h>

void usage(const char *prog) {
    printf("Usage:\n");
    printf("  %s \"string\"\n", prog);
    printf("Options:\n");
    printf("  -v    Verbose (show which digits found)\n");
    printf("  -h    Show this help\n");
}

int main(int argc, char *argv[]) {
    int opt;
    int verbose = 0;

    while ((opt = getopt(argc, argv, "vh")) != -1) {
        switch(opt) {
            case 'v': verbose = 1; break;
            case 'h': usage(argv[0]); return 0;
            default: usage(argv[0]); return 1;
        }
    }

    if (optind >= argc) {
        fprintf(stderr, "Error: string required\n");
        usage(argv[0]);
        return 1;
    }

    char *str = argv[optind];
    int sum = 0;

    if (verbose) printf("Digits found: ");
    for (int i = 0; str[i] != '\0'; i++) {
        if (isdigit(str[i])) {
            sum += str[i] - '0';
            if (verbose) printf("%c ", str[i]);
        }
    }
    if (verbose) printf("\n");
    printf("Sum: %d\n", sum);

    return 0;
}
