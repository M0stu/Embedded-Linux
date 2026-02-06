#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>

void usage(const char *prog)
{
    printf("Usage:\n");
    printf("  %s \"string\"\n", prog);
    printf("  %s -w \"string\"\n", prog);
    printf("Options:\n");
    printf("  -w    Reverse word order\n");
    printf("  -h    Show this help\n");
}

void reverse_chars(const char *str)
{
    size_t len = strlen(str);
    for (ssize_t i = len - 1; i >= 0; i--) {
        putchar(str[i]);
    }
    putchar('\n');
}

void reverse_words(const char *str)
{
    const char *end = str + strlen(str);
    const char *p = end;

    while (p > str) {
        /* Skip trailing spaces */
        while (p > str && isspace((unsigned char)*(p - 1)))
            p--;

        const char *word_end = p;

        /* Find word start */
        while (p > str && !isspace((unsigned char)*(p - 1)))
            p--;

        const char *word_start = p;

        if (word_start < word_end) {
            fwrite(word_start, 1, word_end - word_start, stdout);
            putchar(' ');
        }
    }
    putchar('\n');
}

int main(int argc, char *argv[])
{
    int opt;
    int word_mode = 0;

    while ((opt = getopt(argc, argv, "hw")) != -1) {
        switch (opt) {
        case 'w':
            word_mode = 1;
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
        reverse_words(input);
    else
        reverse_chars(input);

    return 0;
}
