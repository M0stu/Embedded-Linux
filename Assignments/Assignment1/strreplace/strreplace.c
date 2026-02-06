#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

void usage(const char *prog)
{
    printf("Usage:\n");
    printf("  %s \"string\" -o 'old' -n 'new'\n", prog);
    printf("  %s \"string\" -o 'old' -n 'new' -f   # first occurrence only\n", prog);
    printf("Options:\n");
    printf("  -o    Old character (required)\n");
    printf("  -n    New character (required)\n");
    printf("  -f    Replace first occurrence only\n");
    printf("  -h    Show this help\n");
}

int main(int argc, char *argv[])
{
    int opt;
    char old_char = '\0';
    char new_char = '\0';
    int first_only = 0;

    while ((opt = getopt(argc, argv, "ho:n:f")) != -1) {
        switch (opt) {
        case 'o':
            if (strlen(optarg) != 1) {
                fprintf(stderr, "Error: -o requires a single character\n");
                return 1;
            }
            old_char = optarg[0];
            break;
        case 'n':
            if (strlen(optarg) != 1) {
                fprintf(stderr, "Error: -n requires a single character\n");
                return 1;
            }
            new_char = optarg[0];
            break;
        case 'f':
            first_only = 1;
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

    if (old_char == '\0' || new_char == '\0') {
        fprintf(stderr, "Error: both -o and -n options are required\n");
        usage(argv[0]);
        return 1;
    }

    char *str = argv[optind];
    int replaced = 0;

    for (size_t i = 0; i < strlen(str); i++) {
        if (str[i] == old_char) {
            str[i] = new_char;
            replaced = 1;
            if (first_only) break;
        }
    }

    printf("%s\n", str);
    return 0;
}
