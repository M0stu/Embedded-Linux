#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

void usage(const char *prog)
{
    printf("Usage:\n");
    printf("  %s \"string\" -c 'char'\n", prog);
    printf("  %s \"string\" -c 'char' -a  # all occurrences\n", prog);
    printf("Options:\n");
    printf("  -c    Character to find (required)\n");
    printf("  -a    Find all occurrences\n");
    printf("  -h    Show this help\n");
}

int main(int argc, char *argv[])
{
    int opt;
    char find_char = '\0';
    int find_all = 0;

    while ((opt = getopt(argc, argv, "hc:a")) != -1) {
        switch (opt) {
        case 'c':
            if (strlen(optarg) != 1) {
                fprintf(stderr, "Error: -c requires a single character\n");
                return 1;
            }
            find_char = optarg[0];
            break;
        case 'a':
            find_all = 1;
            break;
        case 'h':
            usage(argv[0]);
            return 0;
        default:
            usage(argv[0]);
            return 1;
        }
    }

    if (optind >= argc) {
        fprintf(stderr, "Error: missing string argument\n");
        usage(argv[0]);
        return 1;
    }

    if (find_char == '\0') {
        fprintf(stderr, "Error: -c option is required\n");
        usage(argv[0]);
        return 1;
    }

    const char *str = argv[optind];
    int found = 0;

    if (find_all) {
        int first = 1;
        printf("All positions: ");
        for (size_t i = 0; i < strlen(str); i++) {
            if (str[i] == find_char) {
                if (!first) printf(", ");
                printf("%zu", i);
                first = 0;
                found = 1;
            }
        }
        if (!found) printf("None");
        printf("\n");
    } else {
        const char *pos = strchr(str, find_char);
        if (pos) {
            printf("Found at position %ld\n", pos - str);
        } else {
            printf("Not found\n");
        }
    }

    return 0;
}
