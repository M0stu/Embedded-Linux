#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <ctype.h>

void usage(const char *prog) {
    printf("Usage:\n");
    printf("  %s \"string\"\n", prog);
    printf("Options:\n");
    printf("  -a    Show all character types (Alpha, Digits, Others)\n");
    printf("  -h    Show this help\n");
}

int main(int argc, char *argv[]) {
    int opt;
    int show_all = 0;

    while ((opt = getopt(argc, argv, "ah")) != -1) {
        switch(opt) {
            case 'a': show_all = 1; break;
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
    int alpha = 0, digits = 0, other = 0;

    for (int i = 0; str[i] != '\0'; i++) {
        if (isalpha(str[i])) alpha++;
        else if (isdigit(str[i])) digits++;
        else other++;
    }

    if (show_all) printf("Alpha: %d, Digits: %d, Other: %d\n", alpha, digits, other);
    else printf("Alpha: %d, Digits: %d\n", alpha, digits);

    return 0;
}
