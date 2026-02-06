#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_CHAR 256

void usage(const char *prog) {
    printf("Usage:\n");
    printf("  %s \"string\"          # Show first duplicate\n", prog);
    printf("  %s -a \"string\"       # Show all duplicates\n", prog);
    printf("Options:\n");
    printf("  -a    Show all duplicates\n");
    printf("  -h    Show this help\n");
}

int main(int argc, char *argv[]) {
    int opt;
    int all_mode = 0;

    while ((opt = getopt(argc, argv, "ah")) != -1) {
        switch(opt) {
            case 'a': all_mode = 1; break;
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
    int freq[MAX_CHAR] = {0};

    for (int i = 0; str[i] != '\0'; i++) freq[(unsigned char)str[i]]++;

    if (!all_mode) {
        // Find first duplicate
        for (int i = 0; str[i] != '\0'; i++) {
            if (freq[(unsigned char)str[i]] > 1) {
                printf("%c appears %d times\n", str[i], freq[(unsigned char)str[i]]);
                break;
            }
        }
    } else {
        // Show all duplicates
        int first = 1;
        for (int i = 0; str[i] != '\0'; i++) {
            if (freq[(unsigned char)str[i]] > 1) {
                if (!first) printf(", ");
                printf("%c appears %d times", str[i], freq[(unsigned char)str[i]]);
                first = 0;
                freq[(unsigned char)str[i]] = 0; // prevent duplicate printing
            }
        }
        printf("\n");
    }

    return 0;
}
