#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

void usage(const char *prog) {
    printf("Usage:\n");
    printf("  %s \"string\" -c 'char'       # Remove all occurrences\n", prog);
    printf("  %s \"string\" -c 'char' -f    # Remove first occurrence only\n", prog);
    printf("Options:\n");
    printf("  -c    Character to remove (required)\n");
    printf("  -f    Remove first occurrence only\n");
    printf("  -h    Show this help\n");
}

int main(int argc, char *argv[]) {
    int opt;
    char remove_char = '\0';
    int first_only = 0;

    while ((opt = getopt(argc, argv, "c:fh")) != -1) {
        switch(opt) {
            case 'c': remove_char = optarg[0]; break;
            case 'f': first_only = 1; break;
            case 'h': usage(argv[0]); return 0;
            default: usage(argv[0]); return 1;
        }
    }

    if (remove_char == '\0') {
        fprintf(stderr, "Error: -c <character> is required\n");
        usage(argv[0]);
        return 1;
    }

    if (optind >= argc) {
        fprintf(stderr, "Error: string required\n");
        usage(argv[0]);
        return 1;
    }

    char *str = argv[optind];
    char result[1024]; // assuming max input length
    int j = 0;
    int removed = 0;

    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] == remove_char && (!first_only || removed == 0)) {
            removed = 1;
            continue; // skip this character
        }
        result[j++] = str[i];
    }
    result[j] = '\0';

    printf("%s\n", result);
    return 0;
}
