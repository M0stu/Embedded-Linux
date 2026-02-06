#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <ctype.h>

void usage(const char *prog) {
    printf("Usage:\n");
    printf("  %s \"string\"            # Count words (default)\n", prog);
    printf("Options:\n");
    printf("  -w    Count words (default)\n");
    printf("  -l    Count lines\n");
    printf("  -c    Count characters\n");
    printf("  -h    Show this help\n");
}

int main(int argc, char *argv[]) {
    int opt;
    int mode_words = 1, mode_lines = 0, mode_chars = 0;

    while ((opt = getopt(argc, argv, "hlwc")) != -1) {
        switch(opt) {
            case 'w': mode_words = 1; mode_lines = 0; mode_chars = 0; break;
            case 'l': mode_words = 0; mode_lines = 1; mode_chars = 0; break;
            case 'c': mode_words = 0; mode_lines = 0; mode_chars = 1; break;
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

    if (mode_chars) {
        printf("%lu characters\n", strlen(str));
    } else if (mode_lines) {
        int lines = 1; // at least 1 line if not empty
        for (int i = 0; str[i]; i++) if (str[i] == '\n') lines++;
        printf("%d lines\n", lines);
    } else { // words
        int words = 0;
        int in_word = 0;
        for (int i = 0; str[i]; i++) {
            if (isspace(str[i])) in_word = 0;
            else if (!in_word) { in_word = 1; words++; }
        }
        printf("%d words\n", words);
    }

    return 0;
}
