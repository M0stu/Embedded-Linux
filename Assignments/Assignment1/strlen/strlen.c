#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>

void usage(const char *prog)
{
    printf("Usage: %s [OPTION] \"string\"\n", prog);
    printf("Options:\n");
    printf("  -c    Count characters (default)\n");
    printf("  -w    Count words\n");
    printf("  -h    Show this help\n");
}

int count_words(const char *str)
{
    int count = 0;
    int in_word = 0;

    while (*str) {
        if (isspace((unsigned char)*str)) {
            in_word = 0;
        } else if (!in_word) {
            count++;
            in_word = 1;
        }
        str++;
    }
    return count;
}

int main(int argc, char *argv[])
{
    int opt;
    int word_mode = 0;

    while ((opt = getopt(argc, argv, "cwh")) != -1) {
        switch (opt) {
        case 'w':
            word_mode = 1;
            break;
        case 'c':
            word_mode = 0;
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

    const char *input = argv[optind];

    if (word_mode)
        printf("%d\n", count_words(input));
    else
        printf("%zu\n", strlen(input));

    return 0;
}
