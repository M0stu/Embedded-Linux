#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_CHAR 256

void usage(const char *prog) {
    printf("Usage:\n");
    printf("  %s \"string\"          # Count unique characters\n", prog);
    printf("  %s -l \"string\"       # List unique characters\n", prog);
    printf("Options:\n");
    printf("  -l    List unique characters\n");
    printf("  -h    Show this help\n");
}

int main(int argc, char *argv[]) {
    int opt;
    int list_mode = 0;

    while ((opt = getopt(argc, argv, "lh")) != -1) {
        switch(opt) {
            case 'l': list_mode = 1; break;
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
    int seen[MAX_CHAR] = {0};
    int unique_count = 0;

    // First pass: mark seen characters
    for (int i = 0; str[i] != '\0'; i++) {
        if (!seen[(unsigned char)str[i]]) {
            seen[(unsigned char)str[i]] = 1;
            unique_count++;
        }
    }

    if (!list_mode) {
        printf("%d unique chars\n", unique_count);
    } else {
        int first = 1;
        for (int i = 0; str[i] != '\0'; i++) {
            if (seen[(unsigned char)str[i]]) {
                if (!first) printf(", ");
                printf("%c", str[i]);
                first = 0;
                seen[(unsigned char)str[i]] = 0; // prevent duplicates
            }
        }
        printf("\n");
    }

    return 0;
}
